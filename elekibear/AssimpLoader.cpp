#include "AssimpLoader.h"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <d3dx12.h>
#include <filesystem>
#include <fstream>
#include <cstdlib>

#pragma comment(lib, "assimp-vc142-mtd.lib")

namespace fs = std::filesystem;
using namespace DirectX;

std::wstring GetDirectroyPath(const std::wstring& origin)
{
	fs::path p = origin.c_str();
	return p.remove_filename().c_str();
}

std::string ToUTF8(const std::wstring& value)
{
	auto length = WideCharToMultiByte(CP_UTF8, 0, value.data(), -1, nullptr, 0, nullptr, nullptr);
	auto buffer = new char[length];

	WideCharToMultiByte(CP_UTF8, 0, value.data(), -1, buffer, length, nullptr, nullptr);
	std::string result(buffer);
	delete[] buffer;
	buffer = nullptr;

	return result;
}

//std::string からstd::wstring への変換
std::wstring ToWideString(const std::string str)
{
	auto num1 = MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED | MB_ERR_INVALID_CHARS, str.c_str(), -1, nullptr, 0);
	if (num1 <= 0) {
		return L"";
	}

	std::wstring wstr;
	wstr.resize(static_cast<size_t>(num1 - 1));

	auto num2 = MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED | MB_ERR_INVALID_CHARS, str.c_str(), -1, wstr.data(), num1);
	assert(num1 == num2);

	return wstr;
}

//最終的に呼び出される
bool AssimpLoader::Load(ImportSettings settings)
{
	if (settings.filename == nullptr)
	{
		return false;
	}

	auto& meshes = settings.meshes;
	auto inverseU = settings.inverseU;
	auto inverseV = settings.inverseV;

	auto path = ToUTF8(settings.filename);

	Assimp::Importer importer;
	int flag = 0;
	flag |= aiProcess_Triangulate;
	flag |= aiProcess_PreTransformVertices;
	flag |= aiProcess_CalcTangentSpace;
	flag |= aiProcess_GenSmoothNormals;
	flag |= aiProcess_GenUVCoords;
	flag |= aiProcess_RemoveRedundantMaterials;
	flag |= aiProcess_OptimizeMeshes;

	auto scene = importer.ReadFile(path, flag);

	if (scene == nullptr)
	{
		OutputDebugStringA(importer.GetErrorString());
		return false;
	}

	//読み込んだデータをMesh構造体に変換
	meshes.clear();
	meshes.resize(scene->mNumMeshes);
	for (size_t i = 0; i < meshes.size(); ++i)
	{
		const auto pMesh = scene->mMeshes[i];
		LoadMesh(meshes[i], pMesh, inverseU, inverseV);
		const auto pMaterial = scene->mMaterials[pMesh->mMaterialIndex];
		LoadTexture(settings.filename, meshes[i], pMaterial, scene);
	}

	scene = nullptr;

	return true;
}

//aiMeshからMesh構造体に変換する
// @param dst 変換先のMesh構造体
// @param src 変換元のaiMesh構造体
void AssimpLoader::LoadMesh(Mesh& dst, const aiMesh* src, bool inverseU, bool inverseV)
{
	aiVector3D zero3D(0.0f, 0.0f, 0.0f);
	aiColor4D zero4D(0.0f, 0.0f, 0.0f, 0.0f);

	dst.vertices.resize(src->mNumVertices);

	for(auto i = 0u; i < src->mNumVertices; ++i)
	{
		auto position = &(src->mVertices[i]);
		auto normal = &(src->mNormals[i]);
		auto uv = src->HasTextureCoords(0) ? &(src->mTextureCoords[0][i]) : &zero3D;
		auto tangent = src->HasTangentsAndBitangents() ? &(src->mTangents[i]) : &zero3D;
		auto color = src->HasVertexColors(0) ? &(src->mColors[0][i]) : &zero4D;
	
		//反転オプション指定時はUV座標を反転
		if(inverseU)
		{
			uv->x = 1.0f - uv->x;
		}
		if (inverseV)
		{
			uv->y = 1.0f - uv->y;
		}

		Vertex vertex = {};
		vertex.Position = XMFLOAT3( position->x, position->y, position->z );
		vertex.Normal = XMFLOAT3( normal->x, normal->y, normal->z );
		vertex.UV = XMFLOAT2( uv->x, uv->y );
		vertex.Tangent = XMFLOAT3( tangent->x, tangent->y, tangent->z );
		vertex.Color = XMFLOAT4( color->r, color->g, color->b, color->a );

		dst.vertices[i] = vertex;
	}

	dst.indices.resize(src->mNumFaces * 3);

	for (auto i = 0u; i < src->mNumFaces; ++i)
	{
		const auto& face = src->mFaces[i];

		dst.indices[i * 3 + 0] = face.mIndices[0];
		dst.indices[i * 3 + 1] = face.mIndices[1];
		dst.indices[i * 3 + 2] = face.mIndices[2];
	}

	for(auto i = 0u; i < src->mNumBones; ++i)
	{
		
	}
}

void AssimpLoader::LoadTexture(const wchar_t* filename, Mesh& dst, const aiMaterial* src, const aiScene* scene)
{
	aiString path;
	if (src->Get(AI_MATKEY_TEXTURE_DIFFUSE(0), path) == AI_SUCCESS)
	{
		if (scene != nullptr)
		{
			const aiTexture* embeddedTex = nullptr;
			const std::string texRef(path.C_Str());
			if (!texRef.empty() && texRef[0] == '*') //埋め込みテクスチャか判定
			{
				const size_t index = static_cast<size_t>(std::strtoul(texRef.c_str() + 1, nullptr, 10));
				if (index < scene->mNumTextures)
				{
					embeddedTex = scene->mTextures[index];
				}
			}

			if (embeddedTex != nullptr)
			{
				if (embeddedTex->mHeight == 0 && embeddedTex->mWidth > 0)
				{
					auto dir = GetDirectroyPath(filename);
					std::wstring ext = ToWideString(std::string(embeddedTex->achFormatHint));
					if (ext.empty()) {
						ext = L"png";
					}
					if (ext[0] != L'.') {
						ext = L"." + ext;
					}

					std::wstring textureId = ToWideString(std::string(path.C_Str()));
					for (auto& ch : textureId) {
						if (ch == L'*' || ch == L'/' || ch == L'\\' || ch == L':' || ch == L'"' || ch == L'<' || ch == L'>' || ch == L'|') {
							ch = L'_';
						}
					}

					fs::path outPath = fs::path(dir) / (L"embedded_" + textureId + ext);
					std::ofstream ofs(outPath, std::ios::binary);
					if (!ofs.fail()) {
						ofs.write(reinterpret_cast<const char*>(embeddedTex->pcData), embeddedTex->mWidth);
						ofs.close();
						dst.DiffuseMap = outPath.wstring();
						return;
					}
				}

				dst.DiffuseMap.clear();
				return;
			}
		}

		//テクスチャパスは相対パスで格納されているので、モデルのディレクトリパスを取得して結合する
		auto dir = GetDirectroyPath(filename);
		auto file = std::string(path.C_Str());
		dst.DiffuseMap = dir + ToWideString(file);
	}
	else
	{
		dst.DiffuseMap.clear();
	}
}
#include "AssimpLoader.h"
#include "AssimpLoader.h"
#include "../TransformString.h"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <d3dx12.h>
#include <filesystem>
#include <fstream>
#include <cstdlib>
#include <cstring>
#include <cmath>


namespace fs = std::filesystem;
using namespace DirectX;

static XMFLOAT4X4 transformToXMFLOAT4X4(const aiMatrix4x4& mat) {
	return XMFLOAT4X4(
		mat.a1, mat.a2, mat.a3, mat.a4,
		mat.b1, mat.b2, mat.b3, mat.b4,
		mat.c1, mat.c2, mat.c3, mat.c4,
		mat.d1, mat.d2, mat.d3, mat.d4
	);
}


void AssimpLoader::LoadOffsetsMap(const aiScene* scene) {
	for (size_t i = 0; i < scene->mNumMeshes; ++i) {
		const aiMesh* mesh = scene->mMeshes[i];
		for (size_t j = 0; j < mesh->mNumBones; ++j) {
			const aiBone* bone = mesh->mBones[j];
			offsetsMap.emplace(bone->mName.C_Str(), transformToXMFLOAT4X4(bone->mOffsetMatrix));
		}
	}
}

void AssimpLoader::BuildNodes(const aiNode* ainode, int parent, Skeleton& skeleton) {
	const int idx = static_cast<int>(skeleton.nodes.size());

	Node node;
	node.name = ainode->mName.C_Str();
	node.parentIndex = parent;
	node.local = transformToXMFLOAT4X4(ainode->mTransformation);

	auto it = offsetsMap.find(node.name);
	if (it != offsetsMap.end()) {
		Bone bone;
		bone.name = node.name;
		bone.nodeIndex = idx;
		bone.offset = it->second;
		node.boneIndex = static_cast<int>(skeleton.bones.size());	
		skeleton.bones.push_back(bone);
	}

	skeleton.nodes.push_back(node);
	skeleton.nodeByName[node.name] = idx;

	for (size_t i = 0; i < ainode->mNumChildren; ++i)
	{
		BuildNodes(ainode->mChildren[i], idx, skeleton);
	}
}


void AssimpLoader::LoadModelData(const std::string& path, ModelData& modelData) {
	Assimp::Importer importer;

	importer.SetPropertyInteger(AI_CONFIG_IMPORT_FBX_PRESERVE_PIVOTS, false);

	const aiScene* scene = importer.ReadFile(path,
		aiProcess_Triangulate |
		aiProcess_JoinIdenticalVertices |
		aiProcess_ConvertToLeftHanded |
		aiProcess_LimitBoneWeights |
		aiProcess_CalcTangentSpace
	);

	if (!scene || !scene->mRootNode) {
		std::string msg = "LoadModelData failed: " + path + "\n" + importer.GetErrorString() + "\n";
		OutputDebugStringA(msg.c_str());
		assert(0);
		return;
	}

	ModelData outData;
	LoadOffsetsMap(scene);
	BuildNodes(scene->mRootNode, -1, outData.skeleton);
	if(outData.skeleton.bones.size() > MAX_BONES) {
		assert(0);
	}

  //メッシュ
	std::unordered_map<std::string, int> textureMap;

	for (size_t i = 0; i < scene->mNumMeshes; ++i) {
		const aiMesh* aimesh = scene->mMeshes[i];

		Mesh mesh;
		mesh.materialIndex = aimesh->mMaterialIndex;
		mesh.vertices.resize(aimesh->mNumVertices);
		//頂点情報の読み込み
		for (size_t v = 0; v < aimesh->mNumVertices; ++v) {
			Vertex& vertex = mesh.vertices[v];
			vertex.BoneIndices[0] = 0;
			vertex.BoneIndices[1] = 0;
			vertex.BoneIndices[2] = 0;
			vertex.BoneIndices[3] = 0;
			vertex.BoneWeights[0] = 0.0f;
			vertex.BoneWeights[1] = 0.0f;
			vertex.BoneWeights[2] = 0.0f;
			vertex.BoneWeights[3] = 0.0f;
			vertex.Position = {
				aimesh->mVertices[v].x,
				aimesh->mVertices[v].y,
				aimesh->mVertices[v].z
			};
			if (aimesh->HasNormals()) {
				vertex.Normal = {
					aimesh->mNormals[v].x,
					aimesh->mNormals[v].y,
					aimesh->mNormals[v].z
				};
			}
			if (aimesh->HasTextureCoords(0)) {
				vertex.UV = {
					aimesh->mTextureCoords[0][v].x,
					aimesh->mTextureCoords[0][v].y
				};
			}
			if (aimesh->HasTangentsAndBitangents()) {
				vertex.Tangent = {
					aimesh->mTangents[v].x,
					aimesh->mTangents[v].y,
					aimesh->mTangents[v].z
				};
			}
			if (aimesh->GetNumColorChannels() > 0) {
				vertex.Color = {
					aimesh->mColors[0][v].r,
					aimesh->mColors[0][v].g,
					aimesh->mColors[0][v].b,
					aimesh->mColors[0][v].a
				};
			}
		}

		//インデックス
		for (size_t i = 0; i < aimesh->mNumFaces; ++i) {
			const aiFace& face = aimesh->mFaces[i];
			for (size_t j = 0; j < 3; ++j) {
				mesh.indices.push_back(face.mIndices[j]);
			}
		}

		//ボーン情報
		for (size_t i = 0; i < aimesh->mNumBones; ++i) {
			const aiBone* bone = aimesh->mBones[i];
			auto found = outData.skeleton.nodeByName.find(bone->mName.C_Str());
			if (found == outData.skeleton.nodeByName.end()) {
				assert(0);
			}

			const int nodeIndex = found->second;
			if (nodeIndex < 0 || nodeIndex >= static_cast<int>(outData.skeleton.nodes.size())) {
				continue;
			}
			const int boneIndex = outData.skeleton.nodes[nodeIndex].boneIndex;
			if (boneIndex < 0 || boneIndex >= MAX_BONES) {
				continue;
			}

			for (size_t j = 0; j < bone->mNumWeights; ++j) {
				const aiVertexWeight& aivertexweight = bone->mWeights[j];
				if (aivertexweight.mVertexId >= mesh.vertices.size()) continue;
				for (size_t k = 0; k < 4; ++k) {
					if (mesh.vertices[aivertexweight.mVertexId].BoneWeights[k] == 0.0f) {
						mesh.vertices[aivertexweight.mVertexId].BoneIndices[k] = static_cast<uint32_t>(boneIndex);
						mesh.vertices[aivertexweight.mVertexId].BoneWeights[k] = aivertexweight.mWeight;
						break;
					}
				}
			}
		}

		for (Vertex& vertex : mesh.vertices) {
			float sum = vertex.BoneWeights[0] + vertex.BoneWeights[1] + vertex.BoneWeights[2] + vertex.BoneWeights[3];
			if (sum > 0.0f) { for (float& w : vertex.BoneWeights) w /= sum; }
			else { vertex.BoneWeights[0] = 1.0f; } //骨なし
		}

		//追加: 骨ウェイトのチェック
		for (size_t v = 0; v < mesh.vertices.size(); ++v) {
			const Vertex& vertex = mesh.vertices[v];
			const float w0 = vertex.BoneWeights[0];
			const float w1 = vertex.BoneWeights[1];
			const float w2 = vertex.BoneWeights[2];
			const float w3 = vertex.BoneWeights[3];
			const float sum = w0 + w1 + w2 + w3;

			const bool hasNegative = (w0 < 0.0f) || (w1 < 0.0f) || (w2 < 0.0f) || (w3 < 0.0f);
			const bool finite = std::isfinite(w0) && std::isfinite(w1) && std::isfinite(w2) && std::isfinite(w3) && std::isfinite(sum);
			const bool sumOk = std::fabs(sum - 1.0f) <= 0.01f;
			if (hasNegative || !finite || !sumOk) {
				std::string msg = "[BoneWeightCheck] mesh=" + std::to_string(i)
					+ " vertex=" + std::to_string(v)
					+ " w=(" + std::to_string(w0) + ", " + std::to_string(w1) + ", " + std::to_string(w2) + ", " + std::to_string(w3) + ")"
					+ " sum=" + std::to_string(sum) + "\n";
				OutputDebugStringA(msg.c_str());
			}

			for (size_t k = 0; k < 4; ++k) {
				const uint32_t bi = vertex.BoneIndices[k];
				if (bi >= MAX_BONES) {
					std::string msg = "[BoneIndexCheck] mesh=" + std::to_string(i)
						+ " vertex=" + std::to_string(v)
						+ " slot=" + std::to_string(k)
						+ " boneIndex=" + std::to_string(bi)
						+ " weight=" + std::to_string(vertex.BoneWeights[k]) + "\n";
					OutputDebugStringA(msg.c_str());
				}
			}
		}


		const aiMaterial* material = scene->mMaterials[aimesh->mMaterialIndex];
		aiString texturePath;
		if (material->GetTexture(aiTextureType_DIFFUSE, 0, &texturePath) == AI_SUCCESS)
		{
			mesh.DiffuseMap = texturePath.C_Str();

			// すでに登録済みなら再利用
			auto found = textureMap.find(mesh.DiffuseMap);
			if (found != textureMap.end()) {
				mesh.textureIndex = found->second;
			}
			else {
				const aiTexture* embeddedTex = nullptr;

				// "*0" 形式なら埋め込みテクスチャ参照
				const std::string texRef = texturePath.C_Str();
				if (!texRef.empty() && texRef[0] == '*') {
					const size_t index = static_cast<size_t>(std::strtoul(texRef.c_str() + 1, nullptr, 10));
					if (index < scene->mNumTextures) {
						embeddedTex = scene->mTextures[index];
					}
				}
				else {
					// 参照文字列形式の埋め込み指定にも対応
					embeddedTex = scene->GetEmbeddedTexture(texturePath.C_Str());
				}

				// 埋め込みテクスチャをファイルへ書き出し
                if (embeddedTex != nullptr) {
				   std::string f = TransformString::GetFileName(mesh.DiffuseMap);

					// FBXファイルと同じフォルダに書き出す
					fs::path outDir = fs::path(path).parent_path();
					if (!outDir.empty()) {
						fs::create_directories(outDir);
					}

					TextureData td;
					fs::path outPath;

					if (embeddedTex->mHeight == 0 && embeddedTex->mWidth > 0) {
						// 圧縮テクスチャ (png/jpg 等)
						outPath = outDir / ("embedded_" + f);

						td.hintPath = embeddedTex->achFormatHint;
						td.bytes.resize(embeddedTex->mWidth);
						std::memcpy(td.bytes.data(), embeddedTex->pcData, embeddedTex->mWidth);

						std::ofstream ofs(outPath, std::ios::binary);
						if (!ofs.fail()) {
							ofs.write(reinterpret_cast<const char*>(embeddedTex->pcData), embeddedTex->mWidth);
							ofs.close();
						}
					}
					else if (embeddedTex->mWidth > 0 && embeddedTex->mHeight > 0) {
						// 非圧縮 RGBA を TGA(32bit) として書き出す
						outPath = outDir / ("embedded_" + f + ".tga");
						td.hintPath = "tga";
						td.bytes.resize(static_cast<size_t>(embeddedTex->mWidth) * embeddedTex->mHeight * 4);

						for (unsigned int p = 0; p < embeddedTex->mWidth * embeddedTex->mHeight; ++p) {
							const aiTexel& texel = embeddedTex->pcData[p];
							td.bytes[p * 4 + 0] = texel.b;
							td.bytes[p * 4 + 1] = texel.g;
							td.bytes[p * 4 + 2] = texel.r;
							td.bytes[p * 4 + 3] = texel.a;
						}

						unsigned char tgaHeader[18] = {};
						tgaHeader[2] = 2; // uncompressed true-color
						tgaHeader[12] = static_cast<unsigned char>(embeddedTex->mWidth & 0xFF);
						tgaHeader[13] = static_cast<unsigned char>((embeddedTex->mWidth >> 8) & 0xFF);
						tgaHeader[14] = static_cast<unsigned char>(embeddedTex->mHeight & 0xFF);
						tgaHeader[15] = static_cast<unsigned char>((embeddedTex->mHeight >> 8) & 0xFF);
						tgaHeader[16] = 32;

						std::ofstream ofs(outPath, std::ios::binary);
						if (!ofs.fail()) {
							ofs.write(reinterpret_cast<const char*>(tgaHeader), sizeof(tgaHeader));
							ofs.write(reinterpret_cast<const char*>(td.bytes.data()), td.bytes.size());
							ofs.close();
						}
					}

					if (!outPath.empty()) {
						mesh.DiffuseMap = outPath.string();
						mesh.textureIndex = static_cast<int>(outData.textures.size());
						textureMap[texRef.empty() ? mesh.DiffuseMap : texRef] = mesh.textureIndex;
						outData.textures.push_back(std::move(td));
					}
				}
				// 埋め込みが無ければ mesh.DiffuseMap は外部参照パスのまま
			}
		}
		else
		{
			mesh.DiffuseMap.clear();
			mesh.textureIndex = -1;
		}

		outData.meshes.push_back(std::move(mesh));
	}
	modelData = std::move(outData);
}

void AssimpLoader::LoadClipData(const std::string& path, Clip& clip, Skeleton& skeleton) {
	Assimp::Importer importer;

	importer.SetPropertyBool(AI_CONFIG_IMPORT_FBX_PRESERVE_PIVOTS, false);

	const aiScene* scene = importer.ReadFile(path,
		aiProcess_Triangulate |
		aiProcess_JoinIdenticalVertices |
		aiProcess_ConvertToLeftHanded |
		aiProcess_LimitBoneWeights |
		aiProcess_CalcTangentSpace
		);

	if(!scene || scene->mNumAnimations == 0) {
		assert(0);
	}

	const aiAnimation* aianimation = scene->mAnimations[0];
	Clip outClip;
	outClip.name = aianimation->mName.C_Str();
	outClip.duration = aianimation->mDuration;
	outClip.ticksPerSecond = aianimation->mTicksPerSecond > 0 ? aianimation->mTicksPerSecond : 30.0f;
	
	for (size_t i = 0; i < aianimation->mNumChannels; ++i) {
		const aiNodeAnim* aichannel = aianimation->mChannels[i];
		auto found = skeleton.nodeByName.find(aichannel->mNodeName.C_Str());
		if (found == skeleton.nodeByName.end()) {
			OutputDebugStringA(("Warning: Animation channel for node '" + std::string(aichannel->mNodeName.C_Str()) + "' not found in skeleton.\n").c_str());
			continue;
		}

		Channel channel;
		channel.nodeIndex = found->second;
		for (size_t j = 0; j < aichannel->mNumPositionKeys; ++j) {
			const aiVectorKey& key = aichannel->mPositionKeys[j];
			channel.pos.push_back({ key.mTime, {key.mValue.x, key.mValue.y, key.mValue.z} });
		}
		for (size_t j = 0; j < aichannel->mNumRotationKeys; ++j) {
			const aiQuatKey& key = aichannel->mRotationKeys[j];
			channel.rot.push_back({ key.mTime, {key.mValue.x, key.mValue.y, key.mValue.z, key.mValue.w} });
		}
		for (size_t j = 0; j < aichannel->mNumScalingKeys; ++j) {
			const aiVectorKey& key = aichannel->mScalingKeys[j];
			channel.scale.push_back({ key.mTime, {key.mValue.x, key.mValue.y, key.mValue.z} });
		}
		outClip.channels.push_back(std::move(channel));
	}

	clip = std::move(outClip);
}

#include "AssimpLoader.h"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <d3dx12.h>
#include <filesystem>
#include <fstream>
#include <cstdlib>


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

	importer.SetPropertyInteger(AI_CONFIG_PP_RVC_FLAGS, false);

	const aiScene* scene = importer.ReadFile(path,
		aiProcess_Triangulate |
		aiProcess_JoinIdenticalVertices |
		aiProcess_ConvertToLeftHanded |
		aiProcess_LimitBoneWeights |
		aiProcess_CalcTangentSpace
	);

	ModelData outData;
	LoadOffsetsMap(scene);
	BuildNodes(scene->mRootNode, -1, outData.skeleton);
	if(outData.skeleton.bones.size() > MAX_BONES) {
		assert(0);
	}

	//メッシュ

	
	for (size_t i = 0; i < scene->mNumMeshes; ++i) {
		const aiMesh* aimesh = scene->mMeshes[i];

		Mesh mesh;
		mesh.materialIndex = aimesh->mMaterialIndex;
		mesh.vertices.resize(aimesh->mNumVertices);
		//頂点情報の読み込み
		for (size_t v = 0; v < aimesh->mNumVertices; ++v) {
			Vertex& vertex = mesh.vertices[v];
			vertex.Position = {
				aimesh->mVertices[v].x,
				aimesh->mVertices[v].y,
				aimesh->mVertices[v].z
			};
			if(aimesh->HasNormals()){
				vertex.Normal = {
					aimesh->mNormals[v].x,
					aimesh->mNormals[v].y,
					aimesh->mNormals[v].z
				};
			}
			if(aimesh->HasTextureCoords(0)){
				vertex.UV = {
					aimesh->mTextureCoords[0][v].x,
					aimesh->mTextureCoords[0][v].y
				};
			}
			if(aimesh->HasTangentsAndBitangents()){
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
			if(found == outData.skeleton.nodeByName.end()) {
				assert(0);
			}
			
			for (size_t j = 0; j < bone->mNumWeights; ++j) {
				const aiVertexWeight& aivertexweight = bone->mWeights[j];
				if (aivertexweight.mVertexId >= mesh.vertices.size()) continue;
				for (size_t k = 0; k < 4; ++k) {
					if(mesh.vertices[aivertexweight.mVertexId].BoneWeights[k] == 0.0f) {
						mesh.vertices[aivertexweight.mVertexId].BoneIndices[k] = static_cast<uint32_t>(found->second);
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

		std::unordered_map<std::string, int> textureMap;

		const aiMaterial* material = scene->mMaterials[aimesh->mMaterialIndex];
		aiString texturePath;
		if (material->GetTexture(aiTextureType_DIFFUSE, 0, &texturePath) == AI_SUCCESS)
		{
			mesh.DiffuseMap = texturePath.C_Str();

			const aiTexture* texture = scene->GetEmbeddedTexture(texturePath.C_Str());
			TextureData textureData;
			textureData.hintPath = texture->achFormatHint;
			textureData.data = texture->pcData 
		}
			

		

		outData.meshes.push_back(std::move(mesh));
	}
}

void AssimpLoader::LoadClipData(const std::string& path, Clip& clip, Skeleton& skeleton) {

}

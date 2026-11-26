#ifndef MODEL_H
#define MODEL_H

#include <eng/renderer/mesh.h>
#include <eng/graphics/material/material.h>
#include <eng/graphics/texture/texture.h>
#include <eng/graphics/material/material_library.h>

#include <memory>
#include <string>
#include <vector>
#include <iostream>
#include <chrono>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <eng/core/logger.h>
#include <eng/math/bounds.h>

namespace eng
{
	struct ModelPart
	{
		std::shared_ptr<Mesh> mesh;
		std::shared_ptr<Material> material;
		glm::mat4 transform{ 1.0f };
	};
	class Model
	{
	public:
		explicit Model(const std::string& path, MaterialLibrary& materialLibrary)
			: m_key {path}, m_materialLibrary{materialLibrary}
		{
			LoadModel(path);
		}
		const std::vector<ModelPart>& GetParts() const
		{
			return m_parts;
		}
		const std::string& GetKey() const
		{
			return m_key;
		}
		const Bounds& GetBounds() const
		{
			return m_bounds;
		}
	private:
		void LoadModel(const std::string& path)
		{
			auto now = std::chrono::high_resolution_clock::now();

			Assimp::Importer import;
			const aiScene* scene = import.ReadFile(path, aiProcess_Triangulate |
				aiProcess_FlipUVs);

			if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE ||
				!scene->mRootNode)
			{
				throw std::runtime_error(import.GetErrorString());
				return;
			}
			m_directory = path.substr(0, path.find_last_of('/'));

			LoadMaterials(scene);
			ProcessNode(scene->mRootNode, scene);

			m_bounds = {};
			if (m_hasBounds)
			{
				m_bounds.center = (m_boundsMin + m_boundsMax) * 0.5f;
				m_bounds.extents = (m_boundsMax - m_boundsMin) * 0.5f;
			}

			auto end = std::chrono::high_resolution_clock::now() - now;
			auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end);
			
			Logger::Instance().Info("[Model] Loaded in ", duration);
		}
		void ProcessNode(aiNode* node, const aiScene* scene)
		{
			for (unsigned int i = 0; i < node->mNumMeshes; i++)
			{
				aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
				m_parts.push_back(ProcessMesh(mesh, scene));
			}
			for (unsigned int i = 0; i < node->mNumChildren; i++)
			{
				ProcessNode(node->mChildren[i], scene);
			}
		}
		ModelPart ProcessMesh(aiMesh* mesh, const aiScene*)
		{
			std::vector<float> vertices;
			std::vector<uint32_t> indices;

			VertexLayout layout;
			ModelPart part;

			layout.elements.push_back({
				0,
				3,
				GL_FLOAT,
				0
				});
			layout.elements.push_back({
				1,
				3,
				GL_FLOAT,
				3 * sizeof(float)
				});
			layout.elements.push_back({
				2,
				2,
				GL_FLOAT,
				6 * sizeof(float)
				});
			layout.stride = 8 * sizeof(float);

			for (unsigned int i = 0; i < mesh->mNumVertices; i++)
			{
				auto& vertex = mesh->mVertices[i];
				const glm::vec3 position(vertex.x, vertex.y, vertex.z);

				if (!m_hasBounds)
				{
					m_boundsMin = position;
					m_boundsMax = position;
					m_hasBounds = true;
				}
				else
				{
					m_boundsMin = glm::min(m_boundsMin, position);
					m_boundsMax = glm::max(m_boundsMax, position);
				}
				auto& normal = mesh->mNormals[i];

				vertices.push_back(vertex.x);
				vertices.push_back(vertex.y);
				vertices.push_back(vertex.z);

				vertices.push_back(normal.x);
				vertices.push_back(normal.y);
				vertices.push_back(normal.z);

				if (mesh->mTextureCoords[0])
				{
					auto& texCoords = mesh->mTextureCoords[0];
					vertices.push_back(texCoords[i].x);
					vertices.push_back(texCoords[i].y);
				}
				else
				{
					vertices.push_back(0);
					vertices.push_back(0);
				}
			}
			for (unsigned int i = 0; i < mesh->mNumFaces; i++)
			{
				auto& face = mesh->mFaces[i];
				for (unsigned int j = 0; j < face.mNumIndices; j++)
				{
					indices.push_back(face.mIndices[j]);
				}
			}

			if (mesh->mMaterialIndex >= 0)
			{
				part.material =
					m_materials[mesh->mMaterialIndex];
			}
			else
			{
				part.material = m_materialLibrary.GetMaterial("Silver");				
			}
			part.mesh = std::make_shared<Mesh>(layout, vertices, indices);

			return part;
		}
		void LoadMaterials(const aiScene* scene)
		{
			m_materials.resize(scene->mNumMaterials);

			for (unsigned int i = 0; i < scene->mNumMaterials; ++i)
			{
				aiString materialName;
				scene->mMaterials[i]->Get(AI_MATKEY_NAME, materialName);

				std::string cacheKey =
					m_key + "::" + materialName.C_Str();

				m_materials[i] =
					m_materialLibrary.GetOrCreate(
						scene->mMaterials[i],
						m_directory, cacheKey);
			}
		}

		Bounds m_bounds{};
		glm::vec3 m_boundsMin{ 0.0f };
		glm::vec3 m_boundsMax{ 0.0f };
		bool m_hasBounds = false;

		MaterialLibrary& m_materialLibrary;

		std::vector<ModelPart> m_parts;
		std::string m_directory;
		std::vector<std::shared_ptr<Material>> m_materials;

		std::string m_key;
	};
}
#endif // !MODEL_HH

#ifndef MATERIAL_LIBRARY_H

#define MATERIAL_LIBRARY_H

#include <eng/graphics/material/material.h>
#include <eng/graphics/shader_library.h>
#include <eng/graphics/texture/texture_library.h>
#include <eng/debug/assert.h>

#include <memory>
#include <string>
#include <unordered_map>

#include <assimp/scene.h>
#include <assimp/postprocess.h>

namespace eng
{
	class MaterialLibrary
	{	
	public:
       MaterialLibrary(ShaderLibrary& shaders, TextureLibrary& textures)
			: m_shaders(shaders), m_textures(textures)
		{			
		}

		void Init()
		{			
			m_materials["Default"] = std::make_shared<Material>(
				MaterialProperties{
					glm::vec3(0.1f, 0.1f, 0.1f),
					glm::vec3(0.5f, 0.5f, 0.5f),
					glm::vec3(1.0f, 1.0f, 1.0f),
					32.0f
				});

			m_materials["Emerald"] = std::make_shared<Material>(
				MaterialProperties{
					glm::vec3(0.0215f, 0.1745f, 0.0215f),
					glm::vec3(0.07568f, 0.61424f, 0.07568f),
					glm::vec3(0.633f, 0.727811f, 0.633f),
					76.8f
				});

			m_materials["Jade"] = std::make_shared<Material>(
				MaterialProperties{
					glm::vec3(0.135f, 0.2225f, 0.1575f),
					glm::vec3(0.54f, 0.89f, 0.63f),
					glm::vec3(0.316228f, 0.316228f, 0.316228f),
					12.8f
				});

			m_materials["Obsidian"] = std::make_shared<Material>(
				MaterialProperties{
					glm::vec3(0.05375f, 0.05f, 0.06625f),
					glm::vec3(0.18275f, 0.17f, 0.22525f),
					glm::vec3(0.332741f, 0.328634f, 0.346435f),
					38.4f
				});

			m_materials["Pearl"] = std::make_shared<Material>(
				MaterialProperties{
					glm::vec3(0.25f, 0.20725f, 0.20725f),
					glm::vec3(1.0f, 0.829f, 0.829f),
					glm::vec3(0.296648f, 0.296648f, 0.296648f),
					11.264f
				});

			m_materials["Ruby"] = std::make_shared<Material>(
				MaterialProperties{
					glm::vec3(0.1745f, 0.01175f, 0.01175f),
					glm::vec3(0.61424f, 0.04136f, 0.04136f),
					glm::vec3(0.727811f, 0.626959f, 0.626959f),
					76.8f
				});

			m_materials["Gold"] = std::make_shared<Material>(
				MaterialProperties{
					glm::vec3(0.24725f, 0.1995f, 0.0745f),
					glm::vec3(0.75164f, 0.60648f, 0.22648f),
					glm::vec3(0.628281f, 0.555802f, 0.366065f),
					51.2f
				});

			m_materials["Silver"] = std::make_shared<Material>(
				MaterialProperties{
					glm::vec3(0.19225f, 0.19225f, 0.19225f),
					glm::vec3(0.50754f, 0.50754f, 0.50754f),
					glm::vec3(0.508273f, 0.508273f, 0.508273f),
					51.2f
				});

			m_materials["Bronze"] = std::make_shared<Material>(
				MaterialProperties{
					glm::vec3(0.2125f, 0.1275f, 0.054f),
					glm::vec3(0.714f, 0.4284f, 0.18144f),
					glm::vec3(0.393548f, 0.271906f, 0.166721f),
					25.6f
				});			

			m_materials["Line"] = std::make_shared<Material>(
				MaterialProperties{
					glm::vec3(0.0f, 0.0f, 0.0f),
					glm::vec3(0.0f, 0.0f, 0.0f),
					glm::vec3(0.0f, 0.0f, 0.0f),
					32.0f
				});		
			m_materials["Container"] = std::make_shared<Material>(
				MaterialProperties{
					glm::vec3(0.1f, 0.1f, 0.1f),
					glm::vec3(0.5f, 0.5f, 0.5f),
					glm::vec3(1.0f, 1.0f, 1.0f),
					32.0f
				});
			std::shared_ptr<Texture2D> texture =
				std::make_shared<Texture2D>(ENGINE_ASSET_DIR "/textures/container2/container2.png");
			std::shared_ptr<Texture2D> specular =
				std::make_shared<Texture2D>(ENGINE_ASSET_DIR "/textures/container2/container2_specular.png");
			std::shared_ptr<Texture2D> reflection =
				std::make_shared<Texture2D>(ENGINE_ASSET_DIR "/textures/container2/container2_specular.png");

			m_materials["Container"]->SetDiffuseTexture(texture);
			m_materials["Container"]->SetSpecularMap(specular);
			m_materials["Container"]->SetReflectionMap(reflection);

			for (auto& mat : m_materials)
			{
             mat.second->SetShaderProgram(m_shaders.GetShader("Default"));
			}
			m_materials["Line"]->SetShaderProgram(m_shaders.GetShader("Line"));
		}
		void Clear()
		{
			m_materials.clear();			
		}
		std::shared_ptr<Material> GetOrCreate(aiMaterial* aiMaterial
			, const std::string& directory
			, const std::string& key)
		{
			auto iterator = m_materials.find(key);

			if (iterator != m_materials.end())
				return iterator->second;

			auto material = Create(aiMaterial, directory);
			m_materials.emplace(key, material);

			material->SetShaderProgram(
				m_shaders.GetShader("Default"));

			return material;
		}
		std::shared_ptr<Material> Create(aiMaterial* aiMat, const std::string& directory)
		{
			MaterialProperties props{};

			aiColor3D color;

			if (aiMat->Get(AI_MATKEY_COLOR_AMBIENT, color) == AI_SUCCESS)
				props.ambient = { color.r, color.g, color.b };
			if (aiMat->Get(AI_MATKEY_COLOR_DIFFUSE, color) == AI_SUCCESS)
				props.diffuse = { color.r, color.g, color.b };
			if (aiMat->Get(AI_MATKEY_COLOR_SPECULAR, color) == AI_SUCCESS)
				props.specular = { color.r, color.g, color.b };

			float shininess;
			if (aiMat->Get(AI_MATKEY_SHININESS, shininess) == AI_SUCCESS)
				props.shininess = shininess;

			auto material = std::make_shared<Material>(props);

			if (auto tex =
				LoadMaterialTexture(
					aiMat,
					aiTextureType_DIFFUSE,
					directory))
			{
				material->SetDiffuseTexture(tex);
			}

			if (auto tex =
				LoadMaterialTexture(
					aiMat,
					aiTextureType_SPECULAR,
					directory))
			{
				material->SetSpecularMap(tex);
			}

			if (auto tex =
				LoadMaterialTexture(
					aiMat,
					aiTextureType_EMISSIVE,
					directory))
			{
				material->SetEmissionMap(tex);
			}

			return material;
		}
		std::shared_ptr<Material> GetMaterial(const std::string& name)
		{
			auto material = m_materials.find(name);

			ENG_ASSERT(
				material != m_materials.end(),
				"MATERIAL DOES NOT EXIST");

			return material->second;
		}
		std::unordered_map<std::string, std::shared_ptr<Material>>& GetAll()
		{
			return m_materials;
		}
	private:
		std::shared_ptr<Texture2D> LoadMaterialTexture(aiMaterial* aiMat, aiTextureType type
			, const std::string& directory)
		{
			if (aiMat->GetTextureCount(type) == 0)
				return nullptr;

			aiString path;
			aiMat->GetTexture(type, 0, &path);

			std::string texturePath =
				directory + "/" + path.C_Str();

			return m_textures.GetTexture(texturePath);
		}
		std::unordered_map<std::string, std::shared_ptr<Material>> m_materials;
		ShaderLibrary& m_shaders;
		TextureLibrary& m_textures;		
	};
}
#endif // !MATERIAL_LIBRARY_H



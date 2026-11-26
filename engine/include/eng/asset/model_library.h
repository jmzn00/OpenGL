#ifndef MODEL_LIBRARY_H
#define MODEL_LIBRARY_H

#include <eng/core/logger.h>
#include <eng/renderer/model.h>
#include <eng/graphics/material/material_library.h>
#include <memory>
#include <map>
#include <vector>
#include <iostream>

namespace eng
{
	struct ModelAsset
	{
		std::string name;
		std::string relativePath;
	};
	class ModelLibrary
	{
	public:
		explicit ModelLibrary(MaterialLibrary& materialLibrary)
			: m_materialLibrary{materialLibrary}
		{
		}
		void Init()
		{
			m_assets.push_back({ "Planet", ENGINE_ASSET_DIR"/models/planet/planet.obj" });
			m_assets.push_back({ "Rock", ENGINE_ASSET_DIR"/models/rock/rock.obj" });
			m_assets.push_back({ "Backpack", ENGINE_ASSET_DIR"/models/backpack/backpack.obj" });
			m_assets.push_back({ "Sponza", ENGINE_ASSET_DIR"/models/sponza/sponza.obj" });
			m_assets.push_back({ "Camera", ENGINE_ASSET_DIR"/models/camera/Camera.fbx" });
			m_assets.push_back({ "Peach Castle", ENGINE_ASSET_DIR"/models/peach castle/Peaches Castle.obj" });
		}
		std::shared_ptr<Model> LoadModel(const std::string& relativePath)
		{
			Logger& log = Logger::Instance();

			auto it = m_models.find(relativePath);
			if (it == m_models.end())
			{
				m_models[relativePath] = std::make_shared<Model>(relativePath, m_materialLibrary);
				log.Info("[Model] ", m_models[relativePath].get());
				return m_models[relativePath];
			}
			return it->second;
		}
		const std::vector<ModelAsset>& Assets() const
		{
			return m_assets;
		}
	private:
		MaterialLibrary& m_materialLibrary;
		std::unordered_map<std::string, std::shared_ptr<Model>> m_models;
		std::vector<ModelAsset> m_assets;
	};
}
#endif // !MODEL_LIBRARY_H

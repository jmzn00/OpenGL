#include <eng/game/game_layer.h>

#include <eng/entity/entity.h>
#include <eng/entity/components.h>
#include <eng/asset/asset_manager.h>

#include <vector>
#include <glm.hpp>

#include <cmath>
#include <random>
#include <gtc/constants.hpp>

namespace eng
{
	GameLayer::GameLayer(EngineContext& ctx, Scene& scene)
		: Layer("GameLayer"), m_engine{ctx}, m_scene{scene}
	{
	}
	void GameLayer::OnAttach()
	{
		auto& models = AssetManager::Get().Models();

		auto rockModel = models.LoadModel(
			ENGINE_ASSET_DIR "/models/rock/rock.obj");

		constexpr int amount = 1000;
		constexpr float radius = 10.0f;
		constexpr float offset = 2.5f;

		std::mt19937 random{ std::random_device{}() };
		std::uniform_real_distribution<float> displacement(-offset, offset);
		std::uniform_real_distribution<float> scale(0.05f, 0.25f);
		std::uniform_real_distribution<float> rotation(
			0.0f, glm::two_pi<float>());

		Entity& parent = m_scene.CreateEntity("Rocks");

		for (int i = 0; i < amount; ++i)
		{
			Entity& rock = m_scene.CreateEntity("Rock");
			rock.AddComponent<ModelComponent>().model = rockModel;

			const float angle =
				static_cast<float>(i) / amount * glm::two_pi<float>();

			auto& transform = rock.Transform();

			transform.Translation = glm::vec3(
				std::sin(angle) * radius + displacement(random),
				displacement(random) * 0.4f,
				std::cos(angle) * radius + displacement(random));

			transform.Scale = glm::vec3(scale(random));

			transform.Rotation = glm::vec3(
				rotation(random),
				rotation(random),
				rotation(random));

			m_scene.SetParent(rock.GetID(), parent.GetID());
		}

		Entity& planet = m_scene.CreateEntity("Planet");
		planet.AddComponent<ModelComponent>().model = models.LoadModel(
			ENGINE_ASSET_DIR "/models/planet/planet.obj");

		planet.Transform().SetScale(glm::vec3(1.0f));

	}
	void GameLayer::OnDetach()
	{
	}
	void GameLayer::Update(float dt)
	{
		constexpr float orbitSpeed = 0.1f;
		constexpr float spinSpeed = 0.4f;

		const float angle = orbitSpeed * dt;
		const float cosine = std::cos(angle);
		const float sine = std::sin(angle);

		for (const auto& entity : m_scene.GetEntities())
		{
			if (entity->GetName() != "Rock")
				continue;

			auto& transform = entity->Transform();
			const glm::vec3 position = transform.Translation;

			transform.Translation.x =
				cosine * position.x + sine * position.z;

			transform.Translation.z =
				-sine * position.x + cosine * position.z;

			transform.Rotation.y += spinSpeed * dt;
		}
	}
}
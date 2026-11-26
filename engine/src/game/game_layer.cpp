#include <eng/game/game_layer.h>

#include <eng/entity/entity.h>
#include <eng/entity/components.h>
#include <eng/asset/asset_manager.h>

#include <vector>
#include <glm.hpp>

#include <cmath>
#include <random>
#include <gtc/constants.hpp>

#include <eng/time/stopwatch.h>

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

		constexpr int amount = 50'000;
		constexpr float radius = 75.0f;
		constexpr float offset = 25.5f;

		std::mt19937 random{ std::random_device{}() };
		std::uniform_real_distribution<float> displacement(-offset, offset);
		std::uniform_real_distribution<float> scale(0.05f, 0.25f);
		std::uniform_real_distribution<float> rotation(
			0.0f, glm::two_pi<float>());


		Entity& parent = m_scene.CreateEntity("Rocks");
		for (int i = 0; i < amount; ++i)
		{
			Entity& rock = m_scene.CreateEntity("Rock");
			m_scene.SetParent(rock.GetID(), parent.GetID());
			rock.AddComponent<ModelComponent>().SetModel(rockModel);

			const float angle =
				static_cast<float>(i) / amount * glm::two_pi<float>();

			auto& transform = rock.Transform();

			transform.SetPosition(glm::vec3(
				std::sin(angle) * radius + displacement(random),
				displacement(random) * 0.4f,
				std::cos(angle) * radius + displacement(random)));

			transform.SetScale(glm::vec3(scale(random)));
			
			transform.SetRotation(glm::vec3(
				rotation(random),
				rotation(random),
				rotation(random)));
		}

		Entity& planet = m_scene.CreateEntity("Planet");
		planet.AddComponent<ModelComponent>().SetModel(
			models.LoadModel(ENGINE_ASSET_DIR "/models/planet/planet.obj"));

		planet.Transform().SetScale(glm::vec3(4.0f));

		Entity& light = m_scene.CreateEntity("Light");
		LightComponent& lc = light.AddComponent<LightComponent>();
		lc.type = LightType::Direction;
	}
	void GameLayer::OnDetach()
	{
	}
	void GameLayer::Update(float dt)
	{
		Stopwatch stopwatch;
		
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
			glm::vec3 position = transform.GetPosition();;
			glm::vec3 pos = transform.GetPosition();;
			glm::vec3 rotaion = transform.GetRotation();
		
			
			position.x =
				cosine * pos.x + sine * pos.z;
		
			position.z =
				-sine * pos.x + cosine * pos.z;
		
			rotaion.y += spinSpeed * dt;
		
			transform.SetPosition(position);
			transform.SetRotation(rotaion);
		}		
		Profiler::Get().AddCpuUpdateMs(stopwatch.ElapsedMs());
	}
}
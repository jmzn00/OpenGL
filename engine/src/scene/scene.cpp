#include <eng/scene/scene.h>
#include <eng/renderer/renderer.h>
#include <iostream>

#include <eng/profiler/profiler.h>

#include <algorithm>
#include <unordered_set>

#include <eng/time/stopwatch.h>
#include <eng/math/frustum.h>
namespace eng
{
    Scene::Scene(EngineContext& ctx, const std::string& name)
        : m_engineContext{ ctx }, m_name{ name }
    {              
        std::vector<std::string> faces{
            ENGINE_ASSET_DIR"/textures/skybox/right.jpg", // right -
            ENGINE_ASSET_DIR"/textures/skybox/left.jpg", // left - 
            ENGINE_ASSET_DIR"/textures/skybox/top.jpg", // top
            ENGINE_ASSET_DIR"/textures/skybox/bottom.jpg", // bottom
            ENGINE_ASSET_DIR"/textures/skybox/front.jpg", // front
            ENGINE_ASSET_DIR"/textures/skybox/back.jpg" }; // back

        m_environment.skybox = std::make_shared<CubemapTexture>(faces);
    }
    Entity& Scene::CreateEntity(const std::string& name)
    {		
        m_entities.emplace_back(std::make_unique<Entity>(name));
        m_entities.back()->m_scene = this;        
       
        return *m_entities.back();
    }
    Entity& Scene::CreateEntity()
    {
        return CreateEntity("Entity");
    }
    void Scene::ReplaceEntities(std::vector<std::unique_ptr<Entity>> entities)
    {
        m_entities = std::move(entities);
        for (auto& entity : m_entities)
            entity->m_scene = this;
        MarkRenderablesDirty();
    }
    void Scene::ClearEntities()
    {
        m_entities.clear();
        MarkRenderablesDirty();
    }
    Entity* Scene::FindEntityByName(const std::string_view name) const
    {
        for (auto& entityPtr : m_entities)
        {
            if (entityPtr->GetName() == name)
                return entityPtr.get();
        }
        return nullptr;
    }
    Entity* Scene::FindEntityById(std::uint32_t id) const
    {
        for (auto& entityPtr : m_entities)
        {
            if (entityPtr->GetID() == id)
                return entityPtr.get();
        }
        return nullptr;
    }
    bool Scene::SetParent(std::uint32_t childId
        , std::optional<std::uint32_t> parentId)
    {
        Entity* child = FindEntityById(childId);
        if (child == nullptr)
            return false;

        Entity* parent = nullptr;
        if (parentId.has_value())
        {
            parent = FindEntityById(parentId.value());
            if (parent == nullptr)
                return false;

            std::unordered_set<std::uint32_t> visited;
            Entity* ancestor = parent;

            while (ancestor != nullptr)
            {
                const auto id = ancestor->GetID();
                if (id == childId || !visited.insert(id).second)
                    return false;

                const auto ancestorParent = ancestor->GetParent();
                if (!ancestorParent.has_value())
                    break;

                ancestor = FindEntityById(ancestorParent.value());
                if (!ancestor)
                    return false;
            }
        }    
        if (child->m_relationship.parent == parentId)
            return true;

        if (const auto oldParentId = child->m_relationship.parent)
        {
            Entity* oldParent = FindEntityById(oldParentId.value());
            if (oldParent)
            {
                auto& children = oldParent->m_relationship.children;
                children.erase(
                    std::remove(children.begin(), children.end(), childId),
                    children.end());
            }
        }
        child->m_relationship.parent = parentId;

        if (parent)
        {
            auto& children = parent->m_relationship.children;

            if (std::find(children.begin(), children.end(), childId)
                == children.end())
            {
                children.push_back(childId);
            }
        }
        return true;
    }
    glm::mat4 Scene::GetWorldTransform(const Entity& entity) const
    {
        const glm::mat4 local = entity.Transform().GetTransform();

        if (const auto parentId = entity.GetParent())
        {
            if (const Entity* parent = FindEntityById(*parentId))
                return GetWorldTransform(*parent) * local;
        }

        return local;
    }
    void Scene::Render(Framebuffer& scene, Framebuffer& output)
    {   
        Render(m_camera, scene, output);
    }
    void Scene::Render(Camera& camera, Framebuffer& scene, Framebuffer& output)
    {	         
        Renderer& renderer = Renderer::Get();
        const Frustum frustum(camera.GetProjection() * camera.GetView());

        if (m_renderablesDirty)
        {
            BuildRenderableLists();
            m_renderablesDirty = false;
        }

        renderer.BeginScene(camera, m_environment);
        
        for (const auto& lr : m_lightRenderables)
        {
            renderer.SubmitLight(*lr.entity, *lr.light);
        }
        for (const auto& mr : m_modelRenderables)
        {
            const Model* model = mr.model->GetModel();
            if (!model)
                continue;

            const glm::mat4 world = GetWorldTransform(*mr.entity);       
            
            if (!frustum.Intersercts(model->GetBounds(), world))
                continue;
            
            for (const auto& part : mr.model->GetModel()->GetParts())
            {
                renderer.Submit(
                    {
                        part.mesh.get(),
                        part.material.get(),
                        world,
                        mr.entity
                    });
            }            
        }
        for (const auto& mr : m_meshRenderables)
        {
            if (!mr.mesh->mesh || !mr.mesh->material)
                continue;

            renderer.Submit(
            { mr.mesh->mesh.get()
            , mr.mesh->material.get()
            , GetWorldTransform(*mr.entity)
            , mr.entity
            });
        }                

        renderer.Render(scene, output);
        renderer.EndScene();                        
    }
    void Scene::BuildRenderableLists()
    {        
        m_lightRenderables.clear();
        m_meshRenderables.clear();
        m_modelRenderables.clear();

        for (const auto& entity : m_entities)
        {
            if (auto* lc = entity->TryGetComponent<LightComponent>())
            {                
                m_lightRenderables.push_back({ entity.get(), lc });
            }
            if (auto* mc = entity->TryGetComponent<ModelComponent>())
            {
                m_modelRenderables.push_back({ entity.get(), mc });
            }
            if (auto* mc = entity->TryGetComponent<MeshComponent>())
            {                
                m_meshRenderables.push_back({ entity.get(), mc});
            }
        }
    }
	void Scene::Update(float)
	{        
	}
    const std::vector<std::unique_ptr<Entity>>& Scene::GetEntities() const
    {
        return m_entities;
    }
}

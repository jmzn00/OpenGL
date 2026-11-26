
#include <eng/entity/entity.h>
#include <eng/scene/scene.h>

namespace eng
{
	void Entity::NotifyComponentsChanged()
	{
		if (m_scene)
		{
			m_scene->MarkRenderablesDirty();
		}
	}
}
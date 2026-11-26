#ifndef SCENE_ENVIRONMENT_H
#define SCENE_ENVIRONMENT_H

#include <memory>
#include <eng/graphics/texture/cubemap_texture.h>

namespace eng
{
	struct SceneEnvironment
	{
		std::shared_ptr<CubemapTexture> skybox;
	};	
}
#endif // !SCENE_ENVIROMENT_H

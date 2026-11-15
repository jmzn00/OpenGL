#ifndef RENDER_BATCH_H
#define RENDER_BATCH_H

#include <glm.hpp>
#include <vector>
#include <eng/renderer/mesh.h>
#include <eng/graphics/material/material.h>

namespace eng
{
	struct RenderBatch
	{
		std::vector<glm::mat4> transforms;

		Material* material = nullptr;
		Mesh* mesh = nullptr;
	};
}
#endif // !RENDER_BATCH_H

#ifndef BOUNDS_H
#define BOUNDS_H

#include <glm.hpp>
namespace eng
{
	struct Bounds
	{
		glm::vec3 center{ 0.0f };
		glm::vec3 extents{ 0.0f };
	};
}
#endif // !BOUNDS_H

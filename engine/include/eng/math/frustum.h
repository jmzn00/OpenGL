#ifndef FRUSTUM_H
#define FRUSTUM_H

#include <eng/math/bounds.h>
#include <array>
#include <cmath>
#include <glm.hpp>

namespace eng
{
	class Frustum
	{
	public:
		explicit Frustum(const glm::mat4& viewProjection)
		{
			const auto& m = viewProjection;

			const glm::vec4 r0(m[0][0], m[1][0], m[2][0], m[3][0]);
			const glm::vec4 r1(m[0][1], m[1][1], m[2][1], m[3][1]);
			const glm::vec4 r2(m[0][2], m[1][2], m[2][2], m[3][2]);
			const glm::vec4 r3(m[0][3], m[1][3], m[2][3], m[3][3]);

			m_planes = {
				r3 + r0, // left
				r3 - r0, // right
				r3 + r1, // bottom
				r3 - r1, // top
				r3 + r2, // near
				r3 - r2 // far
			};
		}
		bool Intersercts(const Bounds& localBounds,
			const glm::mat4& world) const
		{
			const glm::vec3 center = glm::vec3(
				world * glm::vec4(localBounds.center, 1.0f));

			const glm::vec3 x =
				glm::vec3(world[0] * localBounds.extents.x);
			const glm::vec3 y =
				glm::vec3(world[1] * localBounds.extents.y);
			const glm::vec3 z =
				glm::vec3(world[2] * localBounds.extents.z);

			for (const glm::vec4& plane : m_planes)
			{
				const glm::vec3 normal(plane);

				const float distance =
					glm::dot(normal, center) + plane.w;

				const float radius =
					std::abs(glm::dot(normal, x)) +
					std::abs(glm::dot(normal, y)) +
					std::abs(glm::dot(normal, z));

				if (distance < -radius)
					return false;				
			}
			return true;
		}
	private:
		std::array<glm::vec4, 6> m_planes;
	};

}
#endif // !FRUSTUM_H

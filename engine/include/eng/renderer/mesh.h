#ifndef MESH_H
#define MESH_H
#include <glad/glad.h>
#include <eng/renderer/vertex_layout.h>
#include <iostream>
#include <string>
#include <glm.hpp>

namespace eng
{
	class Mesh
	{
	public:
		Mesh(const VertexLayout& layout, const std::vector<float>& vertices
			, const std::vector<uint32_t>& indices, GLenum primitiveMode = GL_TRIANGLES)
			: m_vertexLayout(layout), m_vertexCount(vertices.size()), m_indexCount(indices.size())
			, m_primitiveMode {primitiveMode}
		{
			GLint prevVAO = 0;
			glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &prevVAO);

			glGenVertexArrays(1, &m_VAO);
			glBindVertexArray(m_VAO);

			m_VBO = 0;
			glGenBuffers(1, &m_VBO);
			glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
			glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float)
				, vertices.data(), GL_STATIC_DRAW);

			for (auto& element : m_vertexLayout.elements)
			{
				glVertexAttribPointer(element.index, element.size, element.type,
					GL_FALSE, m_vertexLayout.stride, (void*)(uintptr_t)element.offset);
				glEnableVertexAttribArray(element.index);
			}

			m_IVBO = 0;
			glGenBuffers(1, &m_IVBO);
			glBindBuffer(GL_ARRAY_BUFFER, m_IVBO);
			for (GLuint column = 0; column < 4; ++column)
			{
				GLuint location = 3 + column;

				glEnableVertexAttribArray(location);
				glVertexAttribPointer(
					location,
					4,
					GL_FLOAT,
					GL_FALSE,
					sizeof(glm::mat4),
					reinterpret_cast<void*>(sizeof(glm::vec4) * column));

				glVertexAttribDivisor(location, 1);
			}

			m_EBO = 0;
			glGenBuffers(1, &m_EBO);
			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
			glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(uint32_t)
				, indices.data(), GL_STATIC_DRAW);

			// restore previously bound VAO
			glBindVertexArray(static_cast<GLuint>(prevVAO));

			glBindBuffer(GL_ARRAY_BUFFER, 0);
			
			m_vertexCount = (vertices.size() * sizeof(float)) / m_vertexLayout.stride;
			m_indexCount = indices.size();
		}
		~Mesh()
		{		
			glDeleteVertexArrays(1, &m_VAO);
			glDeleteBuffers(1, &m_VBO);
			glDeleteBuffers(1, &m_EBO);
			glDeleteBuffers(1, &m_IVBO);
		}
		Mesh(const Mesh&) = delete;
		Mesh& operator=(const Mesh&) = delete;

		void Bind() const
		{
			glBindVertexArray(m_VAO);
		}
		void Draw() const
		{
			glDrawElements(m_primitiveMode, static_cast<GLsizei>(m_indexCount)
				, GL_UNSIGNED_INT, nullptr);			
		}
		size_t GetVertexCount() const
		{
			return m_vertexCount;
		}

		void SetKey(const std::string& key)
		{
			m_key = key;
		}
		const std::string& GetKey() const
		{
			return m_key;
		}
		void UploadInstances(const std::vector<glm::mat4>& transforms)
		{
			glBindBuffer(GL_ARRAY_BUFFER, m_IVBO);
			glBufferData(
				GL_ARRAY_BUFFER,
				transforms.size() * sizeof(glm::mat4),
				transforms.data(),
				GL_DYNAMIC_DRAW);
			glBindBuffer(GL_ARRAY_BUFFER, 0);
		}
		void DrawInstanced(GLsizei instanceCount) const
		{
			glDrawElementsInstanced(
				m_primitiveMode,
				static_cast<GLsizei>(m_indexCount),
				GL_UNSIGNED_INT,
				nullptr,
				instanceCount);
		}
	private:
		VertexLayout m_vertexLayout;
		GLuint m_VBO{ 0 };
		GLuint m_EBO{ 0 };	
		GLuint m_VAO{ 0 };	
		GLuint m_IVBO{ 0 };

		size_t m_vertexCount{ 0 };
		size_t m_indexCount{ 0 };
		std::string m_key;

		GLenum m_primitiveMode{GL_TRIANGLES};
	};
}
#endif // !MESH_H

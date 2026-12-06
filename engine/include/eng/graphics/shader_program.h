#ifndef SHADER_PROGRAM_H
#define SHADER_PROGRAM_H
#include <glad/glad.h>
#include <string>
#include <vector>

#include <eng/graphics/light/light.h>
#include <glm.hpp>
#include <gtc/type_ptr.hpp>
#include <vec3.hpp>

#include <unordered_map>

namespace eng {
class ShaderProgram {
public:
  explicit ShaderProgram(const char *vertexPath, const char *fragmentPath);
  explicit ShaderProgram(const char *vertexPath, const char *fragmentPath,
                         const char *geometryPath);
  ShaderProgram(const ShaderProgram &) = delete;
  ShaderProgram &operator=(const ShaderProgram &) = delete;
  explicit ShaderProgram(GLuint shaderProgramID);
  ~ShaderProgram();
  GLuint GetId() const;
  GLint GetUniform(const std::string &name) const;

  void SetMat4(const std::string &name, glm::mat4 value) const;
  void SetFloat(const char *name, float x) const;

  void SetInt(const std::string &name, int value) const;
  void SetFloat(const std::string &name, float value) const;
  void SetVec3(const std::string &name, glm::vec3 value) const;
  void SetLight(const RenderLight &light) const;

  void SetPointLights(const std::vector<RenderLight> &lights) const;
  void SetDirectionalLights(const std::vector<RenderLight> &lights) const;
  void SetSpotLights(const std::vector<RenderLight> &lights) const;

  void SetKey(const std::string &key) { m_key = key; }
  const std::string &GetKey() const { return m_key; }

private:
  GLuint m_id{0};
  [[maybe_unused]] std::unordered_map<std::string, GLuint> m_uniforms;
  std::string m_key;
};
} // namespace eng
#endif // !SHADER_PROGRAM_H

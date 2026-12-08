#ifndef OPAQUE_PASS_H
#define OPAQUE_PASS_H

#include <eng/camera/camera.h>
#include <eng/debug/assert.h>
#include <eng/graphics/graphics_api.h>
#include <eng/graphics/shader_program.h>
#include <eng/profiler/profiler.h>
#include <eng/renderer/draw_command.h>
#include <eng/renderer/render_batch.h>
#include <eng/renderer/render_pass.h>

#include <eng/entity/components.h>
#include <eng/graphics/material/material.h>
#include <eng/graphics/texture/cubemap_texture.h>
#include <eng/renderer/mesh.h>
#include <eng/renderer/render_queue.h>
#include <iostream>
#include <vector>

#include <eng/entity/entity.h>

namespace eng {
class OpaquePass : public RenderPass {
public:
  const char *Name() const override { return "Opaque"; }
  RenderStage Stage() const override { return RenderStage::Opaque; }
  void Execute(RenderContext &context) override {
    ShaderProgram *currentShader = nullptr;

    GraphicsAPI::EnableTest(GL_DEPTH_TEST);
    GraphicsAPI::SetStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    GraphicsAPI::SetStencilFunc(GL_ALWAYS, 1, 0xFF);
    GraphicsAPI::SetStencilMask(0xFF);

    for (auto &batch : m_batches)
      batch.transforms.clear();

    for (const auto &cmd : context.renderQueue.opaque) {
      auto it = std::find_if(
          m_batches.begin(), m_batches.end(), [&](const RenderBatch &batch) {
            return batch.mesh == cmd.mesh && batch.material == cmd.material;
          });
      if (it == m_batches.end()) {
        RenderBatch batch;
        batch.material = cmd.material;
        batch.mesh = cmd.mesh;
        batch.transforms.push_back(cmd.worldTransform);

        m_batches.push_back(batch);
      } else {
        it->transforms.push_back(cmd.worldTransform);
      }
    }
    for (const auto &batch : m_batches) {
      ENG_ASSERT(batch.mesh != nullptr, "MESH NULL");
      ENG_ASSERT(batch.material != nullptr, "MATERIAL NULL");

      if (batch.transforms.empty())
        continue;

      batch.material->Bind(context.graphicsAPI);

      ShaderProgram *shader = &batch.material->GetShaderProgram();
      if (shader != currentShader) {
        shader->SetVec3("viewPos", context.camera.GetPosition());
        shader->SetFloat("time", static_cast<float>(-1));
        shader->SetInt("skybox", context.skyboxUnit);

        RenderLights(*shader, context);
        currentShader = shader;
      }

      batch.mesh->UploadInstances(batch.transforms);
      batch.mesh->Bind();
      batch.mesh->DrawInstanced(static_cast<GLsizei>(batch.transforms.size()));

      Profiler::Get().IncrementDrawCalls();
      Profiler::Get().AddTriangles(static_cast<uint32_t>(
          batch.mesh->GetVertexCount() * batch.transforms.size()));
    }
  }

private:
  void RenderLights(const ShaderProgram &shader, const RenderContext &context) {
    shader.SetPointLights(context.pointLights);
    shader.SetDirectionalLights(context.directionalLights);
    shader.SetSpotLights(context.spotLights);
  }
  std::vector<RenderBatch> m_batches;
};
} // namespace eng
#endif // !GEOMETRY_PASS_H

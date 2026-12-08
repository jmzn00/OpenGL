#ifndef MODEL_COMPONENT_H
#define MODEL_COMPONENT_H

#include "eng/renderer/model.h"
#include <memory>

namespace eng {
struct ModelComponent {
public:
  void SetModel(std::shared_ptr<Model> model) { m_model = std::move(model); }
  const Model *GetModel() const { return m_model.get(); }
  const Bounds *GetLocalBounds() const {
    return m_model ? &m_model->GetBounds() : nullptr;
  }

private:
  std::shared_ptr<Model> m_model = nullptr;
};

} // namespace eng

#endif // !MODEL_COMPONENT_H
#define MODEL_COMPONENT_H

#ifndef DEADLOCK_LAYER
#define DEADLOCK_LAYER

#include <eng/core/layer.h>
#include <eng/entity/entity.h>
#include <eng/scene/scene.h>

#include <netinet/in.h>
#include <sys/socket.h>

namespace eng {
class DeadlockLayer final : public Layer {
public:
  DeadlockLayer(Scene &scene);

  void OnAttach() override;
  void OnDetach() override;
  void Update(float dt) override;

private:
  Scene &m_scene;
  Entity *m_entity = nullptr;

  char m_packet[4096];
  int m_fd{socket(AF_INET, SOCK_DGRAM, 0)};
  sockaddr_in m_local{};
};
} // namespace eng
#endif

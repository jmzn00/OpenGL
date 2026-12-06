#include <arpa/inet.h>
#include <cerrno>
#include <cstdio>
#include <deadlock_layer.h>
#include <glm/vec3.hpp>
#include <iostream>
#include <netinet/in.h>
#include <nlohmann/json.hpp>
#include <sys/socket.h>
#include <unistd.h>

namespace eng {
DeadlockLayer::DeadlockLayer(Scene &scene) : m_scene{scene} {}
void DeadlockLayer::OnAttach() {
  m_entity = &m_scene.CreateEntity("DEADLOCK PLAYER");

  if (m_fd < 0) {
    std::perror("SOCKET");
    return;
  }
  m_local.sin_family = AF_INET;
  m_local.sin_port = htons(7777);
  m_local.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

  if (bind(m_fd, reinterpret_cast<const sockaddr *>(&m_local),
           sizeof(m_local)) < 0) {
    std::perror("BIND");
    close(m_fd);
    return;
  }
  std::cout << "Listening on 127.0.0.1:7777" << std::endl;
}
void DeadlockLayer::OnDetach() {}
void DeadlockLayer::Update(float dt) {

  if (m_fd < 0)
    return;

  const auto size = recvfrom(m_fd, m_packet, sizeof(m_packet), MSG_DONTWAIT,
                             nullptr, nullptr);
  if (size < 0) {
    if (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)
      return;

    std::perror("recvfrom");
    close(m_fd);
    return;
  }
  try {
    const auto json = nlohmann::json::parse(m_packet, m_packet + size);

    float x = json.at("x").get<float>();
    float y = json.at("y").get<float>();
    float z = json.at("z").get<float>();

    glm::vec3 position{x, 0, z};

    m_entity->Transform().SetPosition(position);

    std::cout << x << ' ' << y << ' ' << z << '\n';
  } catch (const nlohmann::json::exception &e) {
    std::cerr << "SKIPPING_INVALID_PACKET: " << e.what() << '\n';
  }
}
} // namespace eng

#ifndef RELATIONSHIP_COMPONENT_H
#define RELATIONSHIP_COMPONENT_H

#include <cstdint>
#include <optional>
#include <vector>

namespace eng {
struct RelationshipComponent {
  std::optional<uint32_t> parent;
  std::vector<uint32_t> children;
};

} // namespace eng
#endif

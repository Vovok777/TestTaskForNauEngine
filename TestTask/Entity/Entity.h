#pragma once
#include <cstdint>
class Entity {
 public:
  std::uint32_t id;
  Entity(std::uint32_t id) : id(id) {};
  bool operator==(const Entity& other) const {
    return id == other.id;
  }  // для std::find
};

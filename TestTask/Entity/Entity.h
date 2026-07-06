#pragma once
#include <cstdint>
class Entity {
  std::uint32_t id;

 public:
  Entity(std::uint32_t id) : id(id) {};
  std::uint32_t getId() const { return id; }
  bool operator==(const Entity& other) const {
    return id == other.id;
  }  // для std::find
};

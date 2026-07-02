#pragma once
#include <algorithm>
#include <cstdint>
#include <memory>
#include <typeindex>
#include <unordered_map>
#include <vector>

#include "../Components/TransformComponent.h"
#include "../Entity/Entity.h"
class MovementSystem {
 public:
  static void moving(
      const std::vector<Entity>& entities,
      const std::unordered_map<
          std::uint32_t,
          std::unordered_map<std::type_index, std::unique_ptr<Component>>>&
          components,
      const Vector3& vector_to_move, float dt) {
    std::type_index transformType = std::type_index(typeid(TransformComponent));
    for (const Entity& entity : entities) {
      const auto& entity_it = components.find(entity.id);
      if (entity_it == components.end()) {
        continue;
      }
      const auto& components_map = entity_it->second;
      auto transform_it = components_map.find(transformType);
      if (transform_it == components_map.end()) {
        continue;
      }
      auto* transform =
          static_cast<TransformComponent*>(transform_it->second.get());
      transform->position += vector_to_move * dt;
    }
  }  // статический метод тут выбран, чтобы можно было вызывать функцию без
     // создания объекта. это же просто система - обработка данных в соответсвии
     // с определенной функцией. ничего не хранит, только обрабатывает.
};

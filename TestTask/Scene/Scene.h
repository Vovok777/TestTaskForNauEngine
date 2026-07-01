#pragma once
#include <algorithm>
#include <cstdint>
#include <memory>
#include <typeindex>
#include <unordered_map>
#include <vector>

#include "../Components/Component.h"
#include "../Entity/Entity.h"
#include "../Systems/MovementSystem.h"
class Scene {
 private:
  std::uint32_t next_entity_id = 0;
  std::unordered_map<
      std::uint32_t,
      std::unordered_map<std::type_index, std::unique_ptr<Component>>>
      components;

  std::vector<Entity> entities;

 public:
  void update(float dt) {
    MovementSystem::moving(entities, components, Vector3(0, 2, 0), dt);
  }
  Entity addEntity() {
    Entity entity(next_entity_id);
    entities.push_back(entity);
    next_entity_id++;
    return entity;
  }

  void removeEntity(const Entity& entity) {
    if (components.find(entity.id) != components.end()) {
      components.erase(entity.id);
    }
    auto it = std::find(entities.begin(), entities.end(), entity);
    if (it != entities.end()) {
      std::swap(*it, entities.back());
      entities.pop_back();
    }  // хороший приём, теперь удаляется Entity за O(n) * O(1) (поиск и
       // само удаление)
  }

  template <typename T, typename... Args>
  void addComponentToEntity(const Entity& entity, Args&&... args) {
    static_assert(std::is_base_of_v<Component, T>,
                  "T must derive from Component");
    // проверка для будущего пользователя
    if (std::find(entities.begin(), entities.end(), entity) == entities.end()) {
      return;
    }
    auto& component_map = components[entity.id];
    // получили контейнер для id сущности и заполняем его:
    std::unique_ptr<T> ptr = std::make_unique<T>(std::forward<Args>(args)...);
    component_map[std::type_index(typeid(T))] = std::move(ptr);
  }
  template <typename T>
  T* getComponent(const Entity& entity) {
    static_assert(std::is_base_of_v<Component, T>,
                  "T must derive from Component");
    auto entity_it = components.find(entity.id);
    if (entity_it == components.end()) {
      return nullptr;
    }  // может у сущности нет компонентов и её нет в этом map
    auto& component_map = entity_it->second;
    auto type_it = component_map.find(std::type_index(typeid(T)));
    if (type_it == component_map.end()) {
      return nullptr;
    }
    return static_cast<T*>(type_it->second.get());
  }
  // тут сырой указатель, но это чтобы владение оставалось у scene
  template <typename T>
  bool hasComponent(const Entity& entity) {
    return getComponent<T>(entity) != nullptr;
  }
};

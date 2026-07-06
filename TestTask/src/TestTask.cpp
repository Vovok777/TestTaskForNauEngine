#include <Components/TransformComponent.h>

#include <Scene/Scene.hpp>
#include <iostream>
#include <sol/sol.hpp>
int main() {
  sol::state lua;
  lua.open_libraries(sol::lib::base);

  Scene scene;

  Entity entity_1 = scene.addEntity();
  Entity entity_2 = scene.addEntity();
  Entity entity_3 = scene.addEntity();
  scene.addComponentToEntity<TransformComponent>(
      entity_1, Vector3(1, 0, 7), Quat(0, 0, 0, 1), Vector3(1, 1, 1));
  scene.addComponentToEntity<TransformComponent>(
      entity_2, Vector3(1, 10, 1), Quat(0, 0, 0, 1), Vector3(1, 1, 1));
  scene.addComponentToEntity<TransformComponent>(entity_3);
  std::cout << "Before" << std::endl;
  print(scene.getComponent<TransformComponent>(entity_1)->position);
  print(scene.getComponent<TransformComponent>(entity_2)->position);
  print(scene.getComponent<TransformComponent>(entity_3)->position);
  std::cout << std::endl;
  for (size_t i = 0; i < 4; i++) {
    scene.update(0.5);
  }
  std::cout << "After update, but before lua" << std::endl;
  print(scene.getComponent<TransformComponent>(entity_1)->position);
  print(scene.getComponent<TransformComponent>(entity_2)->position);
  print(scene.getComponent<TransformComponent>(entity_3)->position);
  std::cout << std::endl;
  /////////// lua часть

  TransformComponent* transform =
      scene.getComponent<TransformComponent>(entity_1);
  lua.set_function("get_position", [transform]() {
    return std::make_tuple(float(transform->position.getX()),
                           float(transform->position.getY()),
                           float(transform->position.getZ()));
  });
  lua.set_function("set_position", [transform](float x, float y, float z) {
    transform->position = Vector3(x, y, z);
  });
  lua.script(R"(
        x, y, z = get_position()
        set_position(x + 5, y + 5, z + 5)
    )");

  /////////// lua часть
  std::cout << std::endl;
  std::cout << "After lua. Entity_1 has changed" << std::endl;
  print(scene.getComponent<TransformComponent>(entity_1)->position);
  print(scene.getComponent<TransformComponent>(entity_2)->position);
  print(scene.getComponent<TransformComponent>(entity_3)->position);
  std::cout << std::endl;
  std::cout << "enter any number or letter (better number:))";
  int a;
  std::cin >> a;  // простое и банальное решение, чтобы после сборки, и после
                  // запуска exe файла консоль мгновенно не закрывалась
}

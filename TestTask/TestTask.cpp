#include <iostream>

#include "../TestTask/Components/TransformComponent.h"
#include "../TestTask/Scene/Scene.h"
int main() {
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
  for (size_t i = 0; i < 4; i++) {
    scene.update(0.5);
  }
  std::cout << "After" << std::endl;
  print(scene.getComponent<TransformComponent>(entity_1)->position);
  print(scene.getComponent<TransformComponent>(entity_2)->position);
  print(scene.getComponent<TransformComponent>(entity_3)->position);
  std::cout << "enter any number or letter (better number:))";
  int a;
  std::cin >> a;  // простое и банальное решение, чтобы после сборки, и после
                  // запуска exe файла консоль мгновенно не закрывалась
}

#include <iostream>

#include "../TestTask/Components/TransformComponent.h"
#include "../TestTask/Scene/Scene.h"
int main() {
  Scene scene;

  Entity entity_1 = scene.addEntity();
  scene.addComponentToEntity<TransformComponent>(
      entity_1, Vector3(1, 0, 1), Quat(0, 0, 0, 1), Vector3(1, 1, 1));
  print(scene.getComponent<TransformComponent>(entity_1)->position);
  scene.update(4);
  print(scene.getComponent<TransformComponent>(entity_1)->position);
}

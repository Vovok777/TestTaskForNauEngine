#pragma once
#include <Components/Component.h>

#include <iostream>
#include <vectormath.hpp>

class TransformComponent : public Component {
 public:
  Vector3 position;
  Quat rotation;  // кватерион описывает вращение объекта
  Vector3 scale;
  TransformComponent()
      : position(Vector3(0, 0, 0)),
        rotation(Quat(0, 0, 0, 1)),
        scale(Vector3(1, 1, 1)) {}
  TransformComponent(const Vector3& pos, const Quat& rot, const Vector3& sc)
      : position(pos), rotation(rot), scale(sc) {}
};

void print(Vector3& v) {
  std::cout << "(" << v.getX() << ", " << v.getY() << ", " << v.getZ() << ")"
            << std::endl;
}  // в vectormath такая есть, но она только для debug, а Ubuntu вообще её не
   // видит при сборке. поэтому я написал свою

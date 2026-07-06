#pragma once
#include <Components/Component.h>

#include <algorithm>
class HealthComponent : public Component {
 public:
  float current_hp;
  float max_hp;
  HealthComponent() {
    current_hp = 1;
    max_hp = 1;
  }
  // решил так сделать. это, думаю, будет удобно, если делать в игре объекты с
  // возможностью их разрушить за 1 удар. то есть конструктор по умолчанию будет
  // делать объекту 1 хп и ничего самому не нужно писать
  HealthComponent(float current, float max)
      : current_hp(std::clamp(current, 0.0f, max)),
        max_hp(std::max(0.0f, max))  // защита от некоректных значений
  {}
};

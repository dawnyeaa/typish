#ifndef CAMERA_H
#define CAMERA_H
#include <glfw/glfw3.h>
#include <glm/glm.hpp>

#include "transform.h"

class Camera {
public:
  Camera();

  void setPosition(float x, float y, float z);

  void onKeyboard(GLFWwindow* window, int key, int scancode, int action, int mods);

  vec3 getPosition();

  glm::mat4 getMatrix();
private:
  Transform transform;
  float moveSpeed = 1.f;
};

#endif //CAMERA_H

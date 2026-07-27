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
  void updateFromInput(GLFWwindow* window, float deltaTime);

  vec3 getPosition();

  mat4 getMatrix();
private:
  Transform transform;
  float upLookBound = 0.1f;
  float downLookBound = 0.1f;
  float moveSpeed = 5.f;
  float lookSpeed = 10.f;
  glm::vec2 lastMousePos;
};

#endif //CAMERA_H

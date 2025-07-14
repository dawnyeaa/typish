#include "camera.h"

#include <format>
#include <iostream>

Camera::Camera() {
  transform = Transform();
  transform.setPosition(0.f, 0.f, 0.f);
  transform.setRotation(0.f, 0.f, 0.f);
}

void Camera::setPosition(float x, float y, float z) {
  transform.setPosition(x, y, z);
}

void Camera::onKeyboard(GLFWwindow *window, int key, int scancode, int action, int mods) {
  switch (key) {
    case GLFW_KEY_UP:
      transform.move(transform.forward() * moveSpeed);
      break;
    case GLFW_KEY_DOWN:
      transform.move(-transform.forward() * moveSpeed);
      break;
    case GLFW_KEY_LEFT:
      transform.move(-transform.right() * moveSpeed);
      break;
    case GLFW_KEY_RIGHT:
      transform.move(transform.right() * moveSpeed);
      break;
    case GLFW_KEY_PAGE_UP:
      transform.move(0.f, moveSpeed, 0.f);
      break;
    case GLFW_KEY_PAGE_DOWN:
      transform.move(0.f, -moveSpeed, 0.f);
      break;
    case GLFW_KEY_EQUAL:
      moveSpeed += 0.1f;
      std::cout << std::format("speed changed to {}", moveSpeed) << std::endl;
      break;
    case GLFW_KEY_MINUS:
      moveSpeed -= 0.1f;
      if (moveSpeed < 0.1f) {
        moveSpeed = 0.1f;
      }
      std::cout << std::format("speed changed to {}", moveSpeed) << std::endl;
      break;
    default:
      break;
  }
}

glm::mat4 Camera::getMatrix() {
  glm::mat4 mat = transform.getMatrix();
  mat[3] *= -1;
  mat[3].w = 1;
  return mat;
}

vec3 Camera::getPosition() {
  return transform.getPosition();
}








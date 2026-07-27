#include "camera.h"

#include <format>
#include <iostream>

#include "glmhelpers.h"

Camera::Camera() {
  transform = Transform();
  transform.setPosition(vec3(0.f, 0.f, 2.f));
  // transform.setRotation(Quaternion::angleAxis(45.f, glm::vec3up));
  lastMousePos = glm::vec2zero;
}

void Camera::setPosition(float x, float y, float z) {
  transform.setPosition(vec3(x, y, z));
}

void Camera::updateFromInput(GLFWwindow *window, float deltaTime) {

  auto moveDelta = vec3(0, 0, 0);
  if (glfwGetKey(window, GLFW_KEY_W)) {
    moveDelta += glm::normalize(glm::vecProjectOnPlane(transform.forward(), glm::vec3up));
  }
  if (glfwGetKey(window, GLFW_KEY_S)) {
    moveDelta -= glm::normalize(glm::vecProjectOnPlane(transform.forward(), glm::vec3up));
  }
  if (glfwGetKey(window, GLFW_KEY_A)) {
    moveDelta -= glm::normalize(glm::vecProjectOnPlane(transform.right(), glm::vec3up));
  }
  if (glfwGetKey(window, GLFW_KEY_D)) {
    moveDelta += glm::normalize(glm::vecProjectOnPlane(transform.right(), glm::vec3up));
  }
  if (glfwGetKey(window, GLFW_KEY_SPACE)) {
    moveDelta += glm::vec3up;
  }
  if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT)) {
    moveDelta -= glm::vec3up;
  }
  transform.move(moveDelta * moveSpeed * deltaTime);

  glm::vec<2, double> mousePos{};
  glfwGetCursorPos(window, &mousePos.x, &mousePos.y);
  auto mousePosF = static_cast<glm::vec<2, float>>(mousePos);
  auto mouseDelta = mousePosF - lastMousePos;

  // rotate camera with mouseDelta
  mouseDelta *= moveSpeed * lookSpeed * deltaTime;
  auto aim = -transform.forward();

  auto right = transform.right();

  auto upAngle = glm::vecAngle(-aim, glm::vec3up)-glm::max(upLookBound, 0.01f);
  auto downAngle = glm::vecAngle(-aim, -glm::vec3up)-glm::max(downLookBound, 0.01f);

  if (upAngle < -mouseDelta.y) {
    mouseDelta.y = -upAngle;
  }
  else if (downAngle < mouseDelta.y) {
    mouseDelta.y = downAngle;
  }

  aim = Rotor3::anglePlane(-mouseDelta.y, right) * Rotor3::anglePlane(-mouseDelta.x, glm::bvup) * aim;
  transform.setRotation(Rotor3::lookRotation(aim));

  lastMousePos = mousePosF;
}

void Camera::onKeyboard(GLFWwindow *window, int key, int scancode, int action, int mods) {
  switch (key) {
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

mat4 Camera::getMatrix() {
  mat4 mat = transform.getInverseMatrix();
  return mat;
}

vec3 Camera::getPosition() {
  return transform.getPosition();
}








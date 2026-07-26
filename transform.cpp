#include "transform.h"
#include "glmhelpers.h"

void Transform::setPosition(float x, float y, float z) {
  position.x = x;
  position.y = y;
  position.z = z;

  setMatricesDirty();
}

void Transform::setPosition(vec3 pos) {
  position = pos;

  setMatricesDirty();
}

void Transform::setRotation(Quaternion q) {
  rotation = q;

  setMatricesDirty();
}

void Transform::setScale(float scale) {
  this->scale.x = scale;
  this->scale.y = scale;
  this->scale.z = scale;

  setMatricesDirty();
}

void Transform::setScale(float x, float y, float z) {
  scale.x = x;
  scale.y = y;
  scale.z = z;

  setMatricesDirty();
}

void Transform::setScale(vec3 scale) {
  this->scale = scale;
}

vec3 Transform::getPosition() {
  return position;
}

Quaternion Transform::getRotation() {
  return rotation;
}

vec3 Transform::getScale() {
  return scale;
}

void Transform::move(float x, float y, float z) {
  position.x += x;
  position.y += y;
  position.z += z;

  setMatricesDirty();
}

void Transform::move(vec3 offset) {
  position += offset;

  setMatricesDirty();
}

mat4 Transform::getMatrix() {
  if (modelMatrixSet) return modelMatrix;

  mat4 scale(this->scale.x, 0.f,           0.f,           0.f,
             0.f,           this->scale.y, 0.f,            0.f,
             0.f,           0.f,           this->scale.z, 0.f,
             0.f,           0.f,           0.f,           1.f);

  mat4 translation(1.f,        0.f,        0.f,        0.f,
                   0.f,        1.f,        0.f,         0.f,
                   0.f,        0.f,        1.f,        0.f,
                   position.x, position.y, position.z, 1.f);

  mat4 rotation = this->rotation.toMatrix();

  mat4 transform = translation * rotation * scale;

  modelMatrix = transform;
  modelMatrixSet = true;

  return transform;
}

mat4 Transform::getInverseMatrix() {
  if (inverseModelMatrixSet) return inverseModelMatrix;

  mat4 transform = inverse(getMatrix());

  inverseModelMatrix = transform;
  inverseModelMatrixSet = true;

  return transform;
}

void Transform::setMatricesDirty() {
  modelMatrixSet = false;
  inverseModelMatrixSet = false;
}

vec3 Transform::forward() {
  return rotation * -glm::vec3forward;
}

vec3 Transform::up() {
  return rotation * glm::vec3up;
}

vec3 Transform::right() {
  return rotation * glm::vec3right;
}






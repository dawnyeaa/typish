#ifndef TRANSFORM_H
#define TRANSFORM_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "quaternion.h"

using glm::vec3, glm::vec4, glm::mat4;

class Transform {
public:
  Transform() {}

  vec3 forward();
  vec3 up();
  vec3 right();

  vec3 getPosition();
  Quaternion getRotation();
  vec3 getScale();

  void setPosition(float x, float y, float z);
  void setPosition(vec3 pos);
  void setRotation(Quaternion q);
  void setScale(float scale);
  void setScale(float x, float y, float z);
  void setScale(vec3 scale);

  void move(float x, float y, float z);
  void move(vec3 offset);

  mat4 getMatrix();
  mat4 getInverseMatrix();
private:
  void setMatricesDirty();

  mat4 modelMatrix;
  mat4 inverseModelMatrix;
  bool modelMatrixSet = false;
  bool inverseModelMatrixSet = false;

  vec3 position = vec3(0.f, 0.f, 0.f);
  Quaternion rotation = Quaternion(0.f, 0.f, 0.f, 1.f);
  vec3 scale = vec3(1.f, 1.f, 1.f);
};

#endif //TRANSFORM_H

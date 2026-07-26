//
// Created by holly on 10/7/26.
//

#ifndef TYPISH_QUATERNION_H
#define TYPISH_QUATERNION_H
#include <glm/glm.hpp>
#include <glm/mat3x3.hpp>
#include <glm/vec3.hpp>

#include "glmhelpers.h"

using glm::vec3;

struct Quaternion {
public:
  static Quaternion angleAxis(float angle, vec3 axis);
  static Quaternion lookRotation(vec3 forward, vec3 up = glm::vec3up);
  static Quaternion identity();

  Quaternion(float x, float y, float z, float w);
  Quaternion(glm::mat3 mat);

  Quaternion inverse() const;
  glm::mat4 toMatrix() const;

  vec3 operator*(const vec3& point) const;
  Quaternion operator*(const Quaternion& other) const;
  Quaternion& operator*=(const Quaternion& other);

  float x = 0, y = 0, z = 0, w = 1;
};


#endif //TYPISH_QUATERNION_H

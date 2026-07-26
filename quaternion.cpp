//
// Created by holly on 10/7/26.
//

#include "quaternion.h"

#include <glm/geometric.hpp>

Quaternion::Quaternion(const float x, const float y, const float z, const float w) {
  this->x = x;
  this->y = y;
  this->z = z;
  this->w = w;
}

Quaternion::Quaternion(glm::mat3 mat) {
  // Determine which of w,x,y, or z has the largest absolute value
  float fourWSquaredMinus1 = mat[0][0] + mat[1][1] + mat[2][2];
  float fourXSquaredMinus1 = mat[0][0] - mat[1][1] - mat[2][2];
  float fourYSquaredMinus1 = mat[1][1] - mat[0][0] - mat[2][2];
  float fourZSquaredMinus1 = mat[2][2] - mat[0][0] - mat[1][1];

  int biggestIndex = 0;
  float fourBiggestSquaredMinus1 = fourWSquaredMinus1;

  if (fourXSquaredMinus1 > fourBiggestSquaredMinus1) {
      fourBiggestSquaredMinus1 = fourXSquaredMinus1;
      biggestIndex = 1;
  }
  if (fourYSquaredMinus1 > fourBiggestSquaredMinus1) {
      fourBiggestSquaredMinus1 = fourYSquaredMinus1;
      biggestIndex = 2;
  }
  if (fourZSquaredMinus1 > fourBiggestSquaredMinus1) {
      fourBiggestSquaredMinus1 = fourZSquaredMinus1;
      biggestIndex = 3;
  }
  // Perform sqrt and division
  float biggestVal = glm::sqrt(fourBiggestSquaredMinus1 + 1.0f) * 0.5f;
  float mult = 0.25f / biggestVal;

  // Apply table to compute quaternion values
  switch (biggestIndex) {
      case 0:
          w = biggestVal;
          x = (mat[1][2] - mat[2][1]) * mult;
          y = (mat[2][0] - mat[0][2]) * mult;
          z = (mat[0][1] - mat[1][0]) * mult;
          break;
      case 1:
          x = biggestVal;
          w = (mat[1][2] - mat[2][1]) * mult;
          y = (mat[0][1] + mat[1][0]) * mult;
          z = (mat[2][0] + mat[0][2]) * mult;
          break;
      case 2:
          y = biggestVal;
          w = (mat[2][0] - mat[0][2]) * mult;
          x = (mat[0][1] + mat[1][0]) * mult;
          z = (mat[1][2] + mat[2][1]) * mult;
          break;
      case 3:
          z = biggestVal;
          w = (mat[0][1] - mat[1][0]) * mult;
          x = (mat[2][0] + mat[0][2]) * mult;
          y = (mat[1][2] + mat[2][1]) * mult;
          break;
  }
}

Quaternion Quaternion::inverse() const {
  return {-x, -y, -z, w};
}

glm::mat4 Quaternion::toMatrix() const {
  auto right = (*this) * glm::vec3right;
  auto up = (*this) * glm::vec3up;
  auto forward = (*this) * glm::vec3forward;
  return {glm::mat4(right.x,   right.y,   right.z,    0,
                    up.x,      up.y,      up.z,      0,
                    forward.x, forward.y, forward.z, 0,
                    0,         0,         0,         1)};
}

Quaternion Quaternion::angleAxis(float angle, vec3 axis) {
  float halfAngleInRadians = glm::radians(angle/2);

  float sineHalfAngle = glm::sin(halfAngleInRadians);
  float cosHalfAngle = glm::cos(halfAngleInRadians);

  Quaternion res(axis.x * sineHalfAngle, axis.y * sineHalfAngle, axis.z * sineHalfAngle, cosHalfAngle);
  return res;
}

Quaternion Quaternion::lookRotation(vec3 forward, vec3 up) {
  vec3 right = glm::normalize(glm::cross(up, forward));
  vec3 orthoUp = glm::cross(forward, right);
  return {glm::mat3(right.x,   right.y,   right.z,
                      orthoUp.x, orthoUp.y, orthoUp.z,
                      forward.x, forward.y, forward.z)};
}

Quaternion Quaternion::identity() {
  return {0.f, 0.f, 0.f, 1.f};
}

vec3 Quaternion::operator*(const vec3& point) const {
  const float x = this->x * 2.f;
  const float y = this->y * 2.f;
  const float z = this->z * 2.f;
  const float xx = this->x * x;
  const float yy = this->y * y;
  const float zz = this->z * z;
  const float xy = this->x * y;
  const float xz = this->x * z;
  const float yz = this->y * z;
  const float wx = this->w * x;
  const float wy = this->w * y;
  const float wz = this->w * z;

  vec3 res;
  res.x = (1.f - (yy + zz)) * point.x + (xy - wz) * point.y + (xz + wy) * point.z;
  res.y = (xy + wz) * point.x + (1.f - (xx + zz)) * point.y + (yz - wx) * point.z;
  res.z = (xz - wy) * point.x + (yz + wx) * point.y + (1.f - (xx + yy)) * point.z;
  return res;
}

Quaternion Quaternion::operator*(const Quaternion& other) const {
  Quaternion result = *this;
  result *= other;
  return result;
}

Quaternion& Quaternion::operator*=(const Quaternion &other) {
  w = (w * other.w) - (x * other.x) - (y * other.y) - (z * other.z);
  x = (x * other.w) + (w * other.x) + (y * other.z) - (z * other.y);
  y = (y * other.w) + (w * other.y) + (z * other.x) - (x * other.z);
  z = (z * other.w) + (w * other.z) + (x * other.y) - (y * other.x);

  return *this;
}

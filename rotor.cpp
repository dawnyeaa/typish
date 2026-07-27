//
// Created by holly on 10/7/26.
//

#include "rotor.h"
#include "glmhelpers.h"

#include <glm/geometric.hpp>

Bivector3::Bivector3(float yz, float xz, float xy) {
  this->yz = yz;
  this->xz = xz;
  this->xy = xy;
}

Bivector3 Bivector3::normalized() const {
  auto mag = glm::sqrt(yz * yz + xz * xz + xy * xy);
  return {yz / mag, xz / mag, xy / mag};
}

Bivector3& Bivector3::normalize() {
  auto mag = glm::sqrt(yz * yz + xz * xz + xy * xy);
  yz = yz / mag;
  xz = xz / mag;
  xy = xy / mag;
  return *this;
}

Rotor3::Rotor3(const float yz, const float xz, const float xy, const float a) {
  this->yz = yz;
  this->xz = xz;
  this->xy = xy;
  this->a = a;
}

Rotor3::Rotor3(const Bivector3& bv, const float a) {
  this->yz = bv.yz;
  this->xz = bv.xz;
  this->xy = bv.xy;
  this->a = a;
}

Rotor3::Rotor3(glm::mat3 mat) {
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
          a = biggestVal;
          yz = (mat[1][2] - mat[2][1]) * mult;
          xz = (mat[2][0] - mat[0][2]) * mult;
          xy = (mat[0][1] - mat[1][0]) * mult;
          break;
      case 1:
          yz = biggestVal;
          a = (mat[1][2] - mat[2][1]) * mult;
          xz = (mat[0][1] + mat[1][0]) * mult;
          xy = (mat[2][0] + mat[0][2]) * mult;
          break;
      case 2:
          xz = biggestVal;
          a = (mat[2][0] - mat[0][2]) * mult;
          yz = (mat[0][1] + mat[1][0]) * mult;
          xy = (mat[1][2] + mat[2][1]) * mult;
          break;
      case 3:
          xy = biggestVal;
          a = (mat[0][1] - mat[1][0]) * mult;
          yz = (mat[2][0] + mat[0][2]) * mult;
          xz = (mat[1][2] + mat[2][1]) * mult;
          break;
  }
}

Rotor3 Rotor3::reverse() const {
  return {-yz, -xz, -xy, a};
}

glm::mat4 Rotor3::toMatrix() {
  normalize();
  auto right = (*this) * glm::vec3right;
  auto up = (*this) * glm::vec3up;
  auto forward = (*this) * glm::vec3forward;
  return {glm::mat4(right.x,   right.y,   right.z,    0,
                    up.x,      up.y,      up.z,      0,
                    forward.x, forward.y, forward.z, 0,
                    0,         0,         0,         1)};
}

Rotor3 Rotor3::anglePlane(float angle, const vec3& plane) {
  return anglePlane(angle, Bivector3 {plane.x, plane.y, plane.z});
}

Rotor3 Rotor3::anglePlane(float angle, const Bivector3& plane) {
  float halfAngleInRadians = glm::radians(angle/2);

  float sineHalfAngle = glm::sin(halfAngleInRadians);
  float cosHalfAngle = glm::cos(halfAngleInRadians);

  auto normPlane = plane.normalized();
  Rotor3 res(normPlane.yz * sineHalfAngle, normPlane.xz * sineHalfAngle, normPlane.xy * sineHalfAngle, cosHalfAngle);
  return res.normalize();
}

Rotor3 Rotor3::lookRotation(const vec3& forward, const vec3& up) {
  vec3 right = glm::normalize(glm::cross(up, forward));
  vec3 orthoUp = glm::cross(forward, right);
  return {glm::mat3(right.x,   right.y,   right.z,
                      orthoUp.x, orthoUp.y, orthoUp.z,
                      forward.x, forward.y, forward.z)};
}

Rotor3 Rotor3::identity() {
  return {0.f, 0.f, 0.f, 1.f};
}

Rotor3& Rotor3::normalize() {
  float mag = glm::sqrt(a*a + yz*yz + xz*xz + xy*xy);
  a /= mag; yz /= mag; xz /= mag; xy /= mag;
  return *this;
}

vec3 Rotor3::operator*(const vec3& point) const {
  const float yz = this->yz * 2.f;
  const float xz = this->xz * 2.f;
  const float xy = this->xy * 2.f;
  const float yzyz = this->yz * yz;
  const float xzxz = this->xz * xz;
  const float xyxy = this->xy * xy;
  const float yzxz = this->yz * xz;
  const float yzxy = this->yz * xy;
  const float xzxy = this->xz * xy;
  const float ayz = this->a * yz;
  const float axz = this->a * xz;
  const float axy = this->a * xy;

  vec3 res;
  res.x = (1.f - (xzxz + xyxy)) * point.x + (yzxz - axy) * point.y + (yzxy + axz) * point.z;
  res.y = (yzxz + axy) * point.x + (1.f - (yzyz + xyxy)) * point.y + (xzxy - ayz) * point.z;
  res.z = (yzxy - axz) * point.x + (xzxy + ayz) * point.y + (1.f - (yzyz + xzxz)) * point.z;
  return res;
}

Rotor3 Rotor3::operator*(const Rotor3& q) const {
  Rotor3 result = *this;
  result *= q;
  return result;
}

Rotor3& Rotor3::operator*=(const Rotor3& q) {
  a = (a * q.a) - (yz * q.yz) - (xz * q.xz) - (xy * q.xy);
  yz = (yz * q.a) + (a * q.yz) + (xz * q.xy) - (xy * q.xz);
  xz = (xz * q.a) + (a * q.xz) + (xy * q.yz) - (yz * q.xy);
  xy = (xy * q.a) + (a * q.xy) + (yz * q.xz) - (xz * q.yz);

  return *this;
}

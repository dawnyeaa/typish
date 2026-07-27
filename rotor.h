//
// Created by holly on 10/7/26.
//

#ifndef TYPISH_ROTOR3_H
#define TYPISH_ROTOR3_H
#include <glm/glm.hpp>
#include <glm/mat3x3.hpp>
#include <glm/vec3.hpp>
#include "glmhelpers.h"

using glm::vec3;

struct Bivector3 {
  float yz = 0;
  float xz = 0;
  float xy = 0;

  Bivector3(float yz, float xz, float xy);
  Bivector3 normalized() const;
  Bivector3& normalize();
};

namespace glm {
  static const Bivector3 bvright = Bivector3(1, 0, 0);
  static const Bivector3 bvup = Bivector3(0, 1, 0);
  static const Bivector3 bvforward = Bivector3(0, 0, 1);

  inline Bivector3 wedge(const vec3& u, const vec3& v) {
    auto result = Bivector3(u.y*v.z - u.z*v.y,
                            u.x*v.z - u.z*v.x,
                            u.x*v.y - u.y*v.x);
    return result;
  }
}

struct Rotor3 {
  static Rotor3 anglePlane(float angle, const vec3& plane);
  static Rotor3 anglePlane(float angle, const Bivector3& plane);
  static Rotor3 lookRotation(const vec3& forward, const vec3& up = glm::vec3up);
  static Rotor3 identity();

  Rotor3(float yz, float xz, float xy, float a);
  Rotor3(const Bivector3& bv, float a);
  Rotor3(glm::mat3 mat);

  Rotor3 reverse() const;
  glm::mat4 toMatrix();

  Rotor3& normalize();

  vec3 operator*(const vec3& point) const;
  Rotor3 operator*(const Rotor3& q) const;
  Rotor3& operator*=(const Rotor3& q);

  float yz = 0, xz = 0, xy = 0, a = 1;
};


#endif //TYPISH_ROTOR3_H

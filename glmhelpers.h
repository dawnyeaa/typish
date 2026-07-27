//
// Created by holly on 8/7/26.
//

#ifndef TYPISH_GLMHELPERS_H
#define TYPISH_GLMHELPERS_H
#include <glm/vec3.hpp>

namespace glm {
  static const vec3 vec3right = vec3(1, 0, 0);
  static const vec3 vec3up = vec3(0, 1, 0);
  static const vec3 vec3forward = vec3(0, 0, 1);
  static const vec3 vec3zero = vec3(0, 0, 0);
  static const vec2 vec2zero = vec2(0, 0);
  static vec3 vecProject(vec3 vector, vec3 onNormal) {
    auto dot = glm::dot(vector, onNormal);
    auto result = normalize(onNormal) * dot;
    return result;
  }
  static vec3 vecProjectOnPlane(vec3 vector, vec3 onNormal) {
    auto normalProjected = vecProject(vector, onNormal);
    return vector - normalProjected;
  }
  static float vecSqrMagnitude(const vec3& vec) {
    return dot(vec, vec);
  }
  static float vecAngle(const vec3& a, const vec3& b) {
    auto denom = sqrt(vecSqrMagnitude(a) * vecSqrMagnitude(b));
    if (denom < 1e-15f) return 0.f;

    auto dotp = clamp(dot(a, b), -1.f, 1.f);
    return degrees(acos(dotp));
  }
  static float vecSignedAngle(const vec3& a, const vec3& b, const vec3& axis) {
    auto unsignedAngle = vecAngle(a, b);

    auto crossX = a.y * b.z - a.z * b.y;
    auto crossY = a.z * b.x - a.x * b.z;
    auto crossZ = a.x * b.y - a.y * b.x;
    auto signMult = sign(axis.x * crossX + axis.y * crossY + axis.z * crossZ);
    return unsignedAngle * signMult;
  }
}


#endif //TYPISH_GLMHELPERS_H

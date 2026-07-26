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
}


#endif //TYPISH_GLMHELPERS_H

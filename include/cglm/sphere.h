/*
 * Copyright (c), Recep Aslantas.
 *
 * MIT License (MIT), http://opensource.org/licenses/MIT
 * Full license can be found in the LICENSE file
 */

#ifndef cglm_sphere_h
#define cglm_sphere_h

#include "common.h"
#include "mat4.h"

/*
  Sphere Representation in cglm: [center.x, center.y, center.z, radii]

  You could use this representation or you can convert it to vec4 before call
  any function
 */

/*!
 * @brief helper for getting sphere radius
 *
 * @param[in]   s  sphere
 *
 * @return returns radii
 */
CGLM_INLINE
float
glm_sphere_radii(const vec4 s) {
  return s[3];
}

/*!
 * @brief apply transform to sphere, it is just wrapper for glm_mat4_mulv3
 *
 * @param[in]  s    sphere
 * @param[in]  m    transform matrix
 * @param[out] dest transformed sphere
 */
CGLM_INLINE
void
glm_sphere_transform(const vec4 s, CGLM_CONST mat4 m, vec4 dest) {
  glm_mat4_mulv3(m, s, 1.0f, dest);
  dest[3] = s[3];
}

/*!
 * @brief merges two spheres and creates a new one
 *
 * two sphere must be in same space, for instance if one in world space then
 * the other must be in world space too, not in local space.
 *
 * @param[in]  s1   sphere 1
 * @param[in]  s2   sphere 2
 * @param[out] dest merged/extended sphere
 */
CGLM_INLINE
void
glm_sphere_merge(const vec4 s1, const vec4 s2, vec4 dest) {
  float dist, radii, t;
  vec4  merged;

  dist = glm_vec3_distance(s1, s2);

  /* one sphere contains the other: keep the larger one as is */
  if (dist + glm_min(s1[3], s2[3]) <= glm_max(s1[3], s2[3])) {
    glm_vec4_copy(s1[3] >= s2[3] ? s1 : s2, merged);
  } else {
    /* tight bounding sphere: its diameter spans both spheres, and its
       center lies on the line between the two centers */
    radii = (dist + s1[3] + s2[3]) * 0.5f;
    t     = (radii - s1[3]) / dist;

    merged[0] = s1[0] + (s2[0] - s1[0]) * t;
    merged[1] = s1[1] + (s2[1] - s1[1]) * t;
    merged[2] = s1[2] + (s2[2] - s1[2]) * t;
    merged[3] = radii;
  }

  glm_vec4_copy(merged, dest);
}

/*!
 * @brief check if two sphere intersects
 *
 * @param[in]   s1  sphere
 * @param[in]   s2  other sphere
 */
CGLM_INLINE
bool
glm_sphere_sphere(const vec4 s1, const vec4 s2) {
  return glm_vec3_distance2(s1, s2) <= glm_pow2(s1[3] + s2[3]);
}

/*!
 * @brief check if sphere intersects with point
 *
 * @param[in]   s      sphere
 * @param[in]   point  point
 */
CGLM_INLINE
bool
glm_sphere_point(const vec4 s, const vec3 point) {
  float rr;
  rr = s[3] * s[3];
  return glm_vec3_distance2(point, s) <= rr;
}

#endif /* cglm_sphere_h */

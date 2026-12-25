/*
 * Copyright (c), Recep Aslantas.
 *
 * MIT License (MIT), http://opensource.org/licenses/MIT
 * Full license can be found in the LICENSE file
 */

#include "test_common.h"

TEST_IMPL(GLM_PREFIX, aabb_transform) {
  mat4 m = {
    {-2.0f,  1.0f,  0.0f, 0.0f},
    { 0.5f, -3.0f,  1.0f, 0.0f},
    { 1.0f,  0.0f, -4.0f, 0.0f},
    { 8.0f, -1.0f,  2.0f, 1.0f}
  };
  vec3 box[2] = {{-2.0f, -1.0f, 1.0f}, {3.0f, 4.0f, 5.0f}};
  vec3 dest[2];

  /* reflection and shear select different endpoints on each axis */
  GLM(aabb_transform)(box, m, dest);
  ASSERTIFY(test_assert_vec3_eq(dest[0], (vec3){2.5f, -15.0f, -19.0f}))
  ASSERTIFY(test_assert_vec3_eq(dest[1], (vec3){19.0f, 5.0f, 2.0f}))

  GLM(aabb_transform)(box, m, box);
  ASSERTIFY(test_assert_vec3_eq(box[0], dest[0]))
  ASSERTIFY(test_assert_vec3_eq(box[1], dest[1]))

  TEST_SUCCESS
}

TEST_IMPL(GLM_PREFIX, aabb_frustum) {
  vec4 planes[6] = {{0}};
  vec4 plane     = {2.0f, -3.0f, 4.0f, -38.0f};
  vec3 box[2]    = {{-1.0f, -2.0f, -3.0f}, {4.0f, 5.0f, 6.0f}};
  int  i;

  for (i = 0; i < 6; i++) {
    glm_vec4_copy(plane, planes[i]);
    ASSERT(GLM(aabb_frustum)(box, planes))

    planes[i][3] = nextafterf(plane[3], -INFINITY);
    ASSERT(!GLM(aabb_frustum)(box, planes))
    glm_vec4_zero(planes[i]);
  }

  TEST_SUCCESS
}

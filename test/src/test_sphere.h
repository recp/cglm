/*
 * Copyright (c), Recep Aslantas.
 *
 * MIT License (MIT), http://opensource.org/licenses/MIT
 * Full license can be found in the LICENSE file
 */

#include "test_common.h"

TEST_IMPL(GLM_PREFIX, sphere_merge) {
  vec4 s1   = {0.0f, 0.0f, 0.0f, 1.0f};
  vec4 s2   = {4.0f, 0.0f, 0.0f, 1.0f};
  vec4 big  = {0.0f, 0.0f, 0.0f, 10.0f};
  vec4 dest;

  /* equal spheres: the merged sphere spans from -1 to 5 on x */
  GLM(sphere_merge)(s1, s2, dest);
  ASSERTIFY(test_assert_vec4_eq(dest, (vec4){2.0f, 0.0f, 0.0f, 3.0f}))

  /* merging a sphere with itself must not change it */
  GLM(sphere_merge)(s1, s1, dest);
  ASSERTIFY(test_assert_vec4_eq(dest, s1))

  /* a contained sphere must not grow or move the larger one */
  GLM(sphere_merge)(big, s1, dest);
  ASSERTIFY(test_assert_vec4_eq(dest, big))

  /* unequal spheres: center is weighted towards the larger sphere,
     the merged sphere spans from -1 to 7 on x */
  s2[3] = 3.0f;
  GLM(sphere_merge)(s1, s2, dest);
  ASSERTIFY(test_assert_vec4_eq(dest, (vec4){3.0f, 0.0f, 0.0f, 4.0f}))

  /* dest may alias an input sphere */
  GLM(sphere_merge)(s1, s2, s1);
  ASSERTIFY(test_assert_vec4_eq(s1, (vec4){3.0f, 0.0f, 0.0f, 4.0f}))

  TEST_SUCCESS
}

/*
 * Copyright (c), Recep Aslantas.
 *
 * MIT License (MIT), http://opensource.org/licenses/MIT
 * Full license can be found in the LICENSE file
 */

#include "test_common.h"
#include "../../include/cglm/call/clipspace/ortho_lh_no.h"
#include "../../include/cglm/call/clipspace/ortho_lh_zo.h"
#include "../../include/cglm/call/clipspace/persp_lh_no.h"
#include "../../include/cglm/call/clipspace/persp_lh_zo.h"

TEST_IMPL(GLM_PREFIX, frustum_lh) {
  mat4  m;
  vec4  lb = {-1.0f, -3.0f, 2.0f, 1.0f};
  vec4  rt = { 3.0f,  1.0f, 2.0f, 1.0f};
  vec4  v;
  float d[6], x[2], y[2];
  int   zo;

  for (zo = 0; zo < 2; zo++) {
    if (zo) {
      GLM(frustum_lh_zo)(-1.0f, 3.0f, -3.0f, 1.0f, 2.0f, 10.0f, m);
      GLM(persp_decompv_lh_zo)(m, d);
      GLM(persp_decomp_x_lh_zo)(m, &x[0], &x[1]);
      GLM(persp_decomp_y_lh_zo)(m, &y[0], &y[1]);
    } else {
      GLM(frustum_lh_no)(-1.0f, 3.0f, -3.0f, 1.0f, 2.0f, 10.0f, m);
      GLM(persp_decompv_lh_no)(m, d);
      GLM(persp_decomp_x_lh_no)(m, &x[0], &x[1]);
      GLM(persp_decomp_y_lh_no)(m, &y[0], &y[1]);
    }

    glm_mat4_mulv(m, lb, v);
    ASSERT(test_eq(v[0], -v[3]) && test_eq(v[1], -v[3]))
    ASSERT(test_eq(v[2], zo ? 0.0f : -v[3]))
    glm_mat4_mulv(m, rt, v);
    ASSERT(test_eq(v[0], v[3]) && test_eq(v[1], v[3]))

    ASSERT(test_eq(d[0], 2.0f) && test_eq(d[1], 10.0f))
    ASSERT(test_eq(d[2], rt[1]) && test_eq(d[3], lb[1]))
    ASSERT(test_eq(d[4], lb[0]) && test_eq(d[5], rt[0]))
    ASSERT(test_eq(x[0], lb[0]) && test_eq(x[1], rt[0]))
    ASSERT(test_eq(y[0], rt[1]) && test_eq(y[1], lb[1]))
  }

  TEST_SUCCESS
}

TEST_IMPL(GLM_PREFIX, ortho_aabb_lh) {
  vec3 box[2] = {{-1.0f, -3.0f, 2.0f}, {3.0f, 1.0f, 10.0f}};
  mat4 m, expected;

  GLM(ortho_aabb_lh_no)(box, m);
  glm_ortho_lh_no(-1.0f, 3.0f, -3.0f, 1.0f, 2.0f, 10.0f, expected);
  ASSERTIFY(test_assert_mat4_eq(m, expected))
  GLM(ortho_aabb_p_lh_no)(box, 1.0f, m);
  glm_ortho_lh_no(-2.0f, 4.0f, -4.0f, 2.0f, 1.0f, 11.0f, expected);
  ASSERTIFY(test_assert_mat4_eq(m, expected))
  GLM(ortho_aabb_pz_lh_no)(box, 1.0f, m);
  glm_ortho_lh_no(-1.0f, 3.0f, -3.0f, 1.0f, 1.0f, 11.0f, expected);
  ASSERTIFY(test_assert_mat4_eq(m, expected))

  GLM(ortho_aabb_lh_zo)(box, m);
  glm_ortho_lh_zo(-1.0f, 3.0f, -3.0f, 1.0f, 2.0f, 10.0f, expected);
  ASSERTIFY(test_assert_mat4_eq(m, expected))
  GLM(ortho_aabb_p_lh_zo)(box, 1.0f, m);
  glm_ortho_lh_zo(-2.0f, 4.0f, -4.0f, 2.0f, 1.0f, 11.0f, expected);
  ASSERTIFY(test_assert_mat4_eq(m, expected))
  GLM(ortho_aabb_pz_lh_zo)(box, 1.0f, m);
  glm_ortho_lh_zo(-1.0f, 3.0f, -3.0f, 1.0f, 1.0f, 11.0f, expected);
  ASSERTIFY(test_assert_mat4_eq(m, expected))

  TEST_SUCCESS
}

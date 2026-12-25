/*
 * Copyright (c), Recep Aslantas.
 *
 * MIT License (MIT), http://opensource.org/licenses/MIT
 * Full license can be found in the LICENSE file
 */

#include "test_common.h"

TEST_IMPL(GLM_PREFIX, unprojecti) {
  mat4 model, view, proj, mvp;
  vec4 viewport = {0.0f, 0.0f, 800.0f, 600.0f};
  vec3 pos      = {13.0f, 45.0f, 0.74f};
  vec3 projected, unprojected;

  glm_translate_make(model, (vec3){0.0f, 0.0f, -10.0f});
  glm_lookat((vec3){0.0f, 0.0f, 0.0f}, pos, GLM_YUP, view);

  glm_perspective(GLM_PI_4f, 0.5f, 0.1f, 100.0f, proj);
  glm_mat4_mulN((mat4 *[]){&proj, &view, &model}, 3, mvp);

  GLM(project)(pos, mvp, viewport, projected);

  glm_mat4_inv(mvp, mvp);
  GLM(unprojecti)(projected, mvp, viewport, unprojected);

  /* unprojected of projected vector must be same as original one */
  /* we used 0.01 because of projection floating point errors */
#ifndef CGLM_FAST_MATH
  ASSERT(fabsf(pos[0] - unprojected[0]) < 0.01f)
  ASSERT(fabsf(pos[1] - unprojected[1]) < 0.01f)
  ASSERT(fabsf(pos[2] - unprojected[2]) < 0.01f)
#else
  ASSERT(fabsf(pos[0] - unprojected[0]) < 0.1f)
  ASSERT(fabsf(pos[1] - unprojected[1]) < 0.1f)
  ASSERT(fabsf(pos[2] - unprojected[2]) < 0.1f)
#endif

  TEST_SUCCESS
}

TEST_IMPL(GLM_PREFIX, unproject) {
  mat4 model, view, proj, mvp;
  vec4 viewport = {0.0f, 0.0f, 800.0f, 600.0f};
  vec3 pos      = {13.0f, 45.0f, 0.74f};
  vec3 projected, unprojected;

  glm_translate_make(model, (vec3){0.0f, 0.0f, -10.0f});
  glm_lookat((vec3){0.0f, 0.0f, 0.0f}, pos, GLM_YUP, view);

  glm_perspective(GLM_PI_4f, 0.5f, 0.1f, 100.0f, proj);
  glm_mat4_mulN((mat4 *[]){&proj, &view, &model}, 3, mvp);

  GLM(project)(pos, mvp, viewport, projected);
  GLM(unproject)(projected, mvp, viewport, unprojected);

  /* unprojected of projected vector must be same as original one */
  /* we used 0.01 because of projection floating point errors */

#ifndef CGLM_FAST_MATH
  ASSERT(fabsf(pos[0] - unprojected[0]) < 0.01f)
  ASSERT(fabsf(pos[1] - unprojected[1]) < 0.01f)
  ASSERT(fabsf(pos[2] - unprojected[2]) < 0.01f)
#else
  ASSERT(fabsf(pos[0] - unprojected[0]) < 0.1f)
  ASSERT(fabsf(pos[1] - unprojected[1]) < 0.1f)
  ASSERT(fabsf(pos[2] - unprojected[2]) < 0.1f)
#endif

  TEST_SUCCESS
}

TEST_IMPL(GLM_PREFIX, project) {
  mat4 model, view, proj, mvp;
  vec4 viewport = {0.0f, 0.0f, 800.0f, 600.0f};
  vec3 pos      = {13.0f, 45.0f, 0.74f};
  vec3 projected, unprojected, back;

  glm_translate_make(model, (vec3){0.0f, 0.0f, -10.0f});
  glm_lookat((vec3){0.0f, 0.0f, 0.0f}, pos, GLM_YUP, view);

  glm_perspective_default(0.5f, proj);
  glm_mat4_mulN((mat4 *[]){&proj, &view, &model}, 3, mvp);

  GLM(project)(pos, mvp, viewport, projected);
  GLM(unproject)(projected, mvp, viewport, unprojected);

  /* At z = 0.99989 a depth step exceeds 0.01 in view space. */
  GLM(project)(unprojected, mvp, viewport, back);
  ASSERT(fabsf(projected[0] - back[0]) < 0.1f)
  ASSERT(fabsf(projected[1] - back[1]) < 0.1f)
  ASSERT(test_eq(projected[2], back[2]))

  /* test with no projection */
  glm_mat4_identity(mvp);

  GLM(project)(pos, mvp, viewport, projected);
  GLM(unproject)(projected, mvp, viewport, unprojected);

  ASSERT(test_eq(pos[0], unprojected[0]))
  ASSERT(test_eq(pos[1], unprojected[1]))
  ASSERT(test_eq(pos[2], unprojected[2]))

  TEST_SUCCESS
}

TEST_IMPL(GLM_PREFIX, project_z) {
  mat4  proj;
  vec4  vp = {11.0f, 13.0f, 800.0f, 600.0f};
  vec3  v = {0.0f, 0.0f, 0.0f}, p;
  float depth[] = {0.01f, 0.1f, 1.0f, 10.0f, 45.0f, 100.0f};
  float z;
  int   i;

  glm_perspective_default(0.5f, proj);
  for (i = 0; i < 6; i++) {
    v[2] = proj[2][3] * depth[i];
    z    = (1.0f - 0.01f / depth[i]) / (1.0f - 0.01f / 100.0f);

    GLM(project)(v, proj, vp, p);
    ASSERT(test_eq(p[0], 411.0f))
    ASSERT(test_eq(p[1], 313.0f))
    ASSERT(test_eq(p[2], z))
    ASSERT(test_eq(GLM(project_z)(v, proj), z))
  }

  TEST_SUCCESS
}

TEST_IMPL(GLM_PREFIX, pickmatrix) {
  mat4  m, expected = GLM_MAT4_IDENTITY_INIT;
  vec4  vp = {12.0f, 24.0f, 800.0f, 600.0f};
  vec2  center = {212.0f, 474.0f}, size = {100.0f, 150.0f};

  expected[0][0] = 8.0f;
  expected[1][1] = 4.0f;
  expected[3][0] = 4.0f;
  expected[3][1] = -2.0f;

  GLM(pickmatrix)(center, size, vp, m);
  ASSERTIFY(test_assert_mat4_eq(m, expected))

  size[1] = 0.0f;
  GLM(pickmatrix)(center, size, vp, m);
  ASSERTIFY(test_assert_mat4_eq(m, expected))

  TEST_SUCCESS
}

TEST_IMPL(GLM_PREFIX, project_clipspace) {
  mat4 proj[4], inv;
  vec4 vp = {13.0f, 27.0f, 640.0f, 320.0f};
  vec3 pos = {0.0f, -1.0f, 0.0f}, p, v;
  vec3 window = {173.0f, 227.0f, 0.625f};
  int  i;

  glm_frustum_rh_no(-1, 3, -3, 1, 2, 10, proj[0]);
  glm_frustum_rh_zo(-1, 3, -3, 1, 2, 10, proj[1]);
  glm_frustum_lh_no(-1, 3, -3, 1, 2, 10, proj[2]);
  glm_frustum_lh_zo(-1, 3, -3, 1, 2, 10, proj[3]);

  for (i = 0; i < 4; i++) {
    pos[2] = i < 2 ? -4.0f : 4.0f;
    glm_mat4_inv(proj[i], inv);
    if (i & 1) {
      GLM(project_zo)(pos, proj[i], vp, p);
      ASSERT(test_eq(GLM(project_z_zo)(pos, proj[i]), window[2]))
      GLM(unproject_zo)(window, proj[i], vp, v);
      ASSERTIFY(test_assert_vec3_eq(v, pos))
      GLM(unprojecti_zo)(window, inv, vp, v);
    } else {
      GLM(project_no)(pos, proj[i], vp, p);
      ASSERT(test_eq(GLM(project_z_no)(pos, proj[i]), window[2]))
      GLM(unproject_no)(window, proj[i], vp, v);
      ASSERTIFY(test_assert_vec3_eq(v, pos))
      GLM(unprojecti_no)(window, inv, vp, v);
    }

    ASSERTIFY(test_assert_vec3_eq(v, pos))
    ASSERTIFY(test_assert_vec3_eq(p, window))
  }

  TEST_SUCCESS
}

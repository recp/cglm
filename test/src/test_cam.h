/*
 * Copyright (c), Recep Aslantas.
 *
 * MIT License (MIT), http://opensource.org/licenses/MIT
 * Full license can be found in the LICENSE file
 */

#include "test_common.h"

TEST_IMPL(GLM_PREFIX, frustum) {
  mat4  proj;
  vec4  vp = {0.0f, 0.0f, 800.0f, 600.0f};
  vec3  v, p;
  float left, right, top, bottom, znear, zfar;
#if CGLM_CONFIG_CLIP_CONTROL & CGLM_CLIP_CONTROL_LH_BIT
  float sign = 1.0f;
#else
  float sign = -1.0f;
#endif

  znear  =  0.1f;
  zfar   =  100.0f;
  left   = -100.0f;
  right  =  100.0f;
  bottom = -100.0f;
  top    =  100.0f;

  GLM(frustum)(left, right, bottom, top, znear, zfar, proj);

  ASSERT(test_eq(proj[0][1], 0.0f))
  ASSERT(test_eq(proj[0][2], 0.0f))
  ASSERT(test_eq(proj[0][3], 0.0f))

  ASSERT(test_eq(proj[1][0], 0.0f))
  ASSERT(test_eq(proj[1][2], 0.0f))
  ASSERT(test_eq(proj[1][3], 0.0f))

  ASSERT(test_eq(proj[2][3], sign))

  ASSERT(test_eq(proj[3][0], 0.0f))
  ASSERT(test_eq(proj[3][1], 0.0f))
  ASSERT(test_eq(proj[3][3], 0.0f))

  v[0] = right;
  v[1] = top;
  v[2] = sign * znear;
  GLM(project)(v, proj, vp, p);
  ASSERT(test_eq(p[0], vp[2]))
  ASSERT(test_eq(p[1], vp[3]))
  ASSERT(test_eq(p[2], 0.0f))

  v[2] = sign * zfar;
  GLM(project)(v, proj, vp, p);
  ASSERT(p[0] > vp[2] * 0.5f && p[0] < vp[2])
  ASSERT(p[1] > vp[3] * 0.5f && p[1] < vp[3])
  ASSERT(test_eq(p[2], 1.0f))

  /* not infinity */
  ASSERT(!GLM(vec4_isinf)(proj[0]))
  ASSERT(!GLM(vec4_isinf)(proj[1]))
  ASSERT(!GLM(vec4_isinf)(proj[2]))
  ASSERT(!GLM(vec4_isinf)(proj[3]))

  /* not NaN */
  ASSERT(!GLM(vec4_isnan)(proj[0]))
  ASSERT(!GLM(vec4_isnan)(proj[1]))
  ASSERT(!GLM(vec4_isnan)(proj[2]))
  ASSERT(!GLM(vec4_isnan)(proj[3]))

  TEST_SUCCESS
}

TEST_IMPL(GLM_PREFIX, camera_lookat) {
  mat4 view1, view2;
  vec3 center,
       eye = {0.024f, 14.6f, 67.04f},
       dir = {0.0f, 0.0f, -1.0f},
       up  = {0.0f, 1.0f, 0.0f};

  glm_vec3_add(eye, dir, center);
  glm_lookat(eye, center, up, view1);

  glm_look(eye, dir, up, view2);

  ASSERTIFY(test_assert_mat4_eq(view1, view2))

  TEST_SUCCESS
}

TEST_IMPL(GLM_PREFIX, camera_decomp) {
  mat4  proj, proj2;
  vec4  sizes;
  float aspect, fovy, nearZ, farZ;

  aspect  = 0.782f;
  fovy    = glm_rad(49.984f);
  nearZ   = 0.1f;
  farZ    = 100.0f;

  glm_perspective(fovy, aspect, nearZ, farZ, proj);
  ASSERT(fabsf(aspect  - glm_persp_aspect(proj)) < GLM_FLT_EPSILON)
  ASSERT(fabsf(fovy    - glm_persp_fovy(proj))   < GLM_FLT_EPSILON)
  ASSERT(fabsf(49.984f - glm_deg(glm_persp_fovy(proj))) < GLM_FLT_EPSILON)

  glm_persp_sizes(proj, fovy, sizes);

  glm_frustum(-sizes[0] * 0.5f,
               sizes[0] * 0.5f,
              -sizes[1] * 0.5f,
               sizes[1] * 0.5f,
               nearZ,
               farZ,
               proj2);

  ASSERTIFY(test_assert_mat4_eq(proj, proj2))

  TEST_SUCCESS
}

TEST_IMPL(GLM_PREFIX, perspective_infinite) {
  mat4  m, expected;
  vec4  sizes;
  float bounds[6], n, f;
  float fovy = GLM_PI_2f;

  GLM(perspective_infinite)(fovy, 2.0f, 0.5f, m);
  GLM(persp_decompv)(m, bounds);
  ASSERT(test_eq(bounds[0], 0.5f))
  ASSERT(bounds[1] == INFINITY)
  ASSERT(test_eq(bounds[2], 0.5f) && test_eq(bounds[3], -0.5f))
  ASSERT(test_eq(bounds[4], -1.0f) && test_eq(bounds[5], 1.0f))

  GLM(persp_decomp_z)(m, &n, &f);
  ASSERT(test_eq(n, 0.5f) && f == INFINITY)
  GLM(persp_decomp_far)(m, &f);
  ASSERT(f == INFINITY)

  GLM(persp_sizes)(m, fovy, sizes);
  ASSERT(test_eq(sizes[0], 2.0f) && test_eq(sizes[1], 1.0f))
  ASSERT(sizes[2] == INFINITY && sizes[3] == INFINITY)

  glm_mat4_copy(m, expected);
  GLM(persp_move_far)(m, -100.0f);
  ASSERT(memcmp(m, expected, sizeof(m)) == 0)

  GLM(perspective_default_infinite)(2.0f, m);
  GLM(perspective_infinite)(GLM_PI_4f, 2.0f, 0.01f, expected);
  ASSERTIFY(test_assert_mat4_eq(m, expected))

  GLM(perspective)(fovy, 2.0f, 2.0f, 10.0f, m);
  GLM(persp_move_far)(m, 8.0f);
  GLM(persp_decomp_z)(m, &n, &f);
  ASSERT(test_eq(n, 2.0f) && test_eq(f, 18.0f))

  TEST_SUCCESS
}

TEST_IMPL(GLM_PREFIX, camera_direction) {
  mat4 m, expected;
  vec3 eye = {33554432.0f, 33554432.0f, 33554432.0f};
  vec3 dir = {0.0f, 0.0f, 1.0f};
  vec3 v;
  int  i;

  GLM(look)(eye, dir, GLM_YUP, m);
  GLM(lookat)(GLM_VEC3_ZERO, dir, GLM_YUP, expected);
  for (i = 0; i < 3; i++)
    ASSERTIFY(test_assert_vec4_eq(m[i], expected[i]))

  glm_mat4_mulv3(m, eye, 1.0f, v);
  ASSERTIFY(test_assert_vec3_eq(v, GLM_VEC3_ZERO))

  GLM(look_anyup)(eye, dir, m);
  ASSERT(test_eq(glm_vec3_norm(m[2]), 1.0f))
  glm_mat4_mulv3(m, eye, 1.0f, v);
  ASSERTIFY(test_assert_vec3_eq(v, GLM_VEC3_ZERO))

  TEST_SUCCESS
}

TEST_IMPL(GLM_PREFIX, camera_bounds) {
  mat4  m;
  float n, f, t, b, l, r;
  float d[6];

  GLM(frustum)(-1.0f, 3.0f, -3.0f, 1.0f, 2.0f, 10.0f, m);
  GLM(persp_decomp)(m, &n, &f, &t, &b, &l, &r);
  ASSERT(test_eq(n, 2.0f) && test_eq(f, 10.0f))
  ASSERT(test_eq(l, -1.0f) && test_eq(r, 3.0f))
  ASSERT(test_eq(b, -3.0f) && test_eq(t, 1.0f))

  GLM(persp_decomp_x)(m, &d[4], &d[5]);
  GLM(persp_decomp_y)(m, &d[2], &d[3]);
  GLM(persp_decomp_z)(m, &d[0], &d[1]);
  ASSERT(test_eq(d[0], n) && test_eq(d[1], f))
  ASSERT(test_eq(d[2], t) && test_eq(d[3], b))
  ASSERT(test_eq(d[4], l) && test_eq(d[5], r))

  GLM(perspective_resize)(1.5f, m);
  ASSERT(test_eq(GLM(persp_aspect)(m), 1.5f))
  GLM(persp_decomp_near)(m, &n);
  GLM(persp_decomp_far)(m, &f);
  ASSERT(test_eq(n, 2.0f) && test_eq(f, 10.0f))

  TEST_SUCCESS
}

TEST_IMPL(GLM_PREFIX, camera_ortho) {
  mat4 m, expected;
  vec3 box[2] = {{-1.0f, -3.0f, 2.0f}, {3.0f, 1.0f, 10.0f}};

#if CGLM_CONFIG_CLIP_CONTROL & CGLM_CLIP_CONTROL_RH_BIT
  box[0][2] = -10.0f;
  box[1][2] = -2.0f;
#endif

  GLM(ortho_aabb)(box, m);
  GLM(ortho)(-1, 3, -3, 1, 2, 10, expected);
  ASSERTIFY(test_assert_mat4_eq(m, expected))
  GLM(ortho_aabb_p)(box, 1.0f, m);
  GLM(ortho)(-2, 4, -4, 2, 1, 11, expected);
  ASSERTIFY(test_assert_mat4_eq(m, expected))
  GLM(ortho_aabb_pz)(box, 1.0f, m);
  GLM(ortho)(-1, 3, -3, 1, 1, 11, expected);
  ASSERTIFY(test_assert_mat4_eq(m, expected))

  GLM(ortho_default)(0.5f, m);
  GLM(ortho)(-1, 1, -2, 2, -100, 100, expected);
  ASSERTIFY(test_assert_mat4_eq(m, expected))
  GLM(ortho_default)(2.0f, m);
  GLM(ortho)(-2, 2, -1, 1, -100, 100, expected);
  ASSERTIFY(test_assert_mat4_eq(m, expected))
  GLM(ortho_default_s)(0.5f, 3.0f, m);
  GLM(ortho)(-3, 3, -6, 6, -103, 103, expected);
  ASSERTIFY(test_assert_mat4_eq(m, expected))
  GLM(ortho_default_s)(2.0f, 3.0f, m);
  GLM(ortho)(-6, 6, -3, 3, -103, 103, expected);
  ASSERTIFY(test_assert_mat4_eq(m, expected))

  TEST_SUCCESS
}

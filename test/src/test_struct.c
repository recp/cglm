/*
 * Copyright (c), Recep Aslantas.
 *
 * MIT License (MIT), http://opensource.org/licenses/MIT
 * Full license can be found in the LICENSE file
 */

#include "test_common.h"

TEST_IMPL(ray_aabbs) {
  vec3s box[2] = {{{0.0f, 0.0f, 0.0f}}, {{1.0f, 2.0f, 3.0f}}};
  vec3s origin = {{0.5f, 4.0f, 1.0f}};
  vec3s dir    = {{0.0f, -1.0f, 0.0f}};
  float t1, t2;

  ASSERT(glms_ray_aabb(origin, dir, box, &t1, &t2));
  ASSERT(t1 == 2.0f && t2 == 4.0f);

  TEST_SUCCESS
}

TEST_IMPL(pickmatrixs) {
  mat4s m;
  vec4s vp = {{12.0f, 24.0f, 800.0f, 600.0f}};
  vec2s center = {{212.0f, 474.0f}}, size = {{-1.0f, 150.0f}};

  m = glms_pickmatrix(center, size, vp);
  ASSERTIFY(test_assert_mat4_eq_identity(m.raw))

  TEST_SUCCESS
}

TEST_IMPL(eulers_handed) {
  vec3s   angles = {{0.35f, -0.5f, 0.75f}};
  versors q, lh, rh;
  versor  expected;

#if CGLM_CONFIG_CLIP_CONTROL & CGLM_CLIP_CONTROL_LH_BIT
#  define SELECT_QUAT lh
#else
#  define SELECT_QUAT rh
#endif

#define CHECK_ORDER(order)                                                    \
  lh = glms_euler_ ## order ## _quat_lh(angles);                             \
  rh = glms_euler_ ## order ## _quat_rh(angles);                             \
  glm_euler_ ## order ## _quat_lh(angles.raw, expected);                     \
  ASSERTIFY(test_assert_quat_eq(lh.raw, expected))                           \
  glm_euler_ ## order ## _quat_rh(angles.raw, expected);                     \
  ASSERTIFY(test_assert_quat_eq(rh.raw, expected))                           \
  q = glms_euler_ ## order ## _quat(angles);                                 \
  ASSERTIFY(test_assert_quat_eq(q.raw, SELECT_QUAT.raw))                     \
  glmc_euler_ ## order ## _quat(angles.raw, expected);                       \
  ASSERTIFY(test_assert_quat_eq(expected, SELECT_QUAT.raw))

  CHECK_ORDER(xyz)
  CHECK_ORDER(xzy)
  CHECK_ORDER(yxz)
  CHECK_ORDER(yzx)
  CHECK_ORDER(zxy)
  CHECK_ORDER(zyx)

#undef CHECK_ORDER
#undef SELECT_QUAT

  TEST_SUCCESS
}

TEST_IMPL(perspectives_infinite) {
  mat4s m;
  mat4  expected;
  float f;

  m = glms_perspective_infinite(GLM_PI_2f, 2.0f, 0.5f);
  glm_perspective_infinite(GLM_PI_2f, 2.0f, 0.5f, expected);
  ASSERTIFY(test_assert_mat4_eq(m.raw, expected))
  m = glms_perspective_default_infinite(2.0f);
  glm_perspective_default_infinite(2.0f, expected);
  ASSERTIFY(test_assert_mat4_eq(m.raw, expected))

#define CHECK_PROJECTION(tag, sign, offset)                                   \
  m = glms_perspective_infinite_ ## tag(GLM_PI_2f, 2.0f, 0.5f);              \
  ASSERT(test_eq(m.raw[2][2], sign) && test_eq(m.raw[2][3], sign))          \
  ASSERT(test_eq(m.raw[3][2], offset))                                       \
  glmc_perspective_infinite_ ## tag(GLM_PI_2f, 2.0f, 0.5f, expected);        \
  ASSERTIFY(test_assert_mat4_eq(m.raw, expected))                            \
  glmc_persp_decomp_far_ ## tag(expected, &f);                               \
  ASSERT(f == INFINITY)                                                      \
  m = glms_persp_move_far_ ## tag(m, 12.0f);                                \
  ASSERT(memcmp(m.raw, expected, sizeof(expected)) == 0)                     \
  m = glms_perspective_default_infinite_ ## tag(2.0f);                       \
  glmc_perspective_default_infinite_ ## tag(2.0f, expected);                 \
  ASSERTIFY(test_assert_mat4_eq(m.raw, expected))                            \
  m = glms_perspective_default_ ## tag(2.0f);                                \
  glmc_perspective_default_ ## tag(2.0f, expected);                          \
  ASSERTIFY(test_assert_mat4_eq(m.raw, expected))

  CHECK_PROJECTION(rh_no, -1.0f, -1.0f)
  CHECK_PROJECTION(rh_zo, -1.0f, -0.5f)
  CHECK_PROJECTION(lh_no,  1.0f, -1.0f)
  CHECK_PROJECTION(lh_zo,  1.0f, -0.5f)

#undef CHECK_PROJECTION

  TEST_SUCCESS
}

TEST_IMPL(frustums_clipspace) {
  mat4s m = GLMS_MAT4_IDENTITY_INIT;
  vec4s planes[6], corners[8], split[4];
  vec4  lb = GLMS_CSCOORD_LBN;

  glms_frustum_planes_no(m, planes);
  glms_frustum_corners_no(m, corners);
  ASSERT(test_eq(planes[GLM_NEAR].raw[3], 1.0f))
  ASSERT(test_eq(corners[GLM_LBN].raw[2], -1.0f))

  glms_frustum_planes_zo(m, planes);
  glms_frustum_corners_zo(m, corners);
  ASSERT(test_eq(planes[GLM_NEAR].raw[3], 0.0f))
  ASSERT(test_eq(corners[GLM_LBN].raw[2], 0.0f))

  glms_frustum_corners_at(corners, 1.0f, 2.0f, split);
  ASSERT(test_eq(split[GLM_LBN].raw[2], 0.5f))
  ASSERT(test_eq(split[GLM_RBN].raw[2], 0.5f))

  glms_frustum_planes(m, planes);
  glms_frustum_corners(m, corners);
  ASSERT(test_eq(planes[GLM_NEAR].raw[3], -lb[2]))
  ASSERTIFY(test_assert_vec4_eq(corners[GLM_LBN].raw, lb))

  TEST_SUCCESS
}

TEST_IMPL(mat2x3s_zero_init) {
  mat2x3s mat2x3_zero   = GLMS_MAT2X3_ZERO_INIT;
  test_assert_mat2x3_eq_zero(mat2x3_zero.raw);
  TEST_SUCCESS
}

TEST_IMPL(mat2x3s_zero) {
  mat2x3s mat2x3_zero   = GLMS_MAT2X3_ZERO;
  test_assert_mat2x3_eq_zero(mat2x3_zero.raw);
  TEST_SUCCESS
}

TEST_IMPL(mat2x4s_zero_init) {
  mat2x4s mat2x4_zero   = GLMS_MAT2X4_ZERO_INIT;
  test_assert_mat2x4_eq_zero(mat2x4_zero.raw);
  TEST_SUCCESS
}

TEST_IMPL(mat2x4s_zero) {
  mat2x4s mat2x4_zero   = GLMS_MAT2X4_ZERO;
  test_assert_mat2x4_eq_zero(mat2x4_zero.raw);
  TEST_SUCCESS
}

TEST_IMPL(mat3s_identity_init) {
  mat3s mat3_identity   = GLMS_MAT3_IDENTITY_INIT;
  mat3  mat3_identity_a =  GLM_MAT3_IDENTITY_INIT;
  test_assert_mat3_eq(mat3_identity.raw, mat3_identity_a);
  TEST_SUCCESS
}

TEST_IMPL(mat3s_zero_init) {
  mat3s mat3_zero   = GLMS_MAT3_ZERO_INIT;
  mat3  mat3_zero_a =  GLM_MAT3_ZERO_INIT;
  test_assert_mat3_eq(mat3_zero.raw, mat3_zero_a);
  TEST_SUCCESS
}

TEST_IMPL(mat3x2s_zero_init) {
  mat3x2s mat3x2_zero   = GLMS_MAT3X2_ZERO_INIT;
  test_assert_mat3x2_eq_zero(mat3x2_zero.raw);
  TEST_SUCCESS
}

TEST_IMPL(mat3x2s_zero) {
  mat3x2s mat3x2_zero   = GLMS_MAT3X2_ZERO;
  test_assert_mat3x2_eq_zero(mat3x2_zero.raw);
  TEST_SUCCESS
}

TEST_IMPL(mat3x4s_zero_init) {
  mat3x4s mat3x4_zero   = GLMS_MAT3X4_ZERO_INIT;
  test_assert_mat3x4_eq_zero(mat3x4_zero.raw);
  TEST_SUCCESS
}

TEST_IMPL(mat3x4s_zero) {
  mat3x4s mat3x4_zero   = GLMS_MAT3X4_ZERO;
  test_assert_mat3x4_eq_zero(mat3x4_zero.raw);
  TEST_SUCCESS
}

TEST_IMPL(mat4s_identity_init) {
  mat4s mat4_identity   = GLMS_MAT4_IDENTITY_INIT;
  mat4  mat4_identity_a =  GLM_MAT4_IDENTITY_INIT;
  test_assert_mat4_eq(mat4_identity.raw, mat4_identity_a);
  TEST_SUCCESS
}

TEST_IMPL(mat4s_zero_init) {
  mat4s mat4_zero   = GLMS_MAT4_ZERO_INIT;
  mat4  mat4_zero_a =  GLM_MAT4_ZERO_INIT;
  test_assert_mat4_eq(mat4_zero.raw, mat4_zero_a);
  TEST_SUCCESS
}

TEST_IMPL(mat4x2s_zero_init) {
  mat4x2s mat4x2_zero   = GLMS_MAT4X2_ZERO_INIT;
  test_assert_mat4x2_eq_zero(mat4x2_zero.raw);
  TEST_SUCCESS
}

TEST_IMPL(mat4x2s_zero) {
  mat4x2s mat4x2_zero   = GLMS_MAT4X2_ZERO;
  test_assert_mat4x2_eq_zero(mat4x2_zero.raw);
  TEST_SUCCESS
}

TEST_IMPL(mat4x3s_zero_init) {
  mat4x3s mat4x3_zero   = GLMS_MAT4X3_ZERO_INIT;
  test_assert_mat4x3_eq_zero(mat4x3_zero.raw);
  TEST_SUCCESS
}

TEST_IMPL(mat4x3s_zero) {
  mat4x3s mat4x3_zero   = GLMS_MAT4X3_ZERO;
  test_assert_mat4x3_eq_zero(mat4x3_zero.raw);
  TEST_SUCCESS
}

TEST_IMPL(quats_zero_init) {
  versors quat_zero   = GLMS_QUAT_IDENTITY_INIT;
  versor  quat_zero_a =  GLM_QUAT_IDENTITY_INIT;
  test_assert_quat_eq(quat_zero.raw, quat_zero_a);
  TEST_SUCCESS
}

TEST_IMPL(quats_mat_nonunit) {
  versors q = {{0.0f, 0.0f, 2.0f, 0.0f}};
  mat4s   m4;
  mat3s   m3;
  mat4    expected4 = GLM_MAT4_IDENTITY_INIT;
  mat3    expected3 = GLM_MAT3_IDENTITY_INIT;

  expected4[0][0] = expected4[1][1] = -1.0f;
  expected3[0][0] = expected3[1][1] = -1.0f;

  m4 = glms_quat_mat4(q);
  ASSERTIFY(test_assert_mat4_eq(m4.raw, expected4));
  m4 = glms_quat_mat4t(q);
  ASSERTIFY(test_assert_mat4_eq(m4.raw, expected4));
  m3 = glms_quat_mat3(q);
  ASSERTIFY(test_assert_mat3_eq(m3.raw, expected3));
  m3 = glms_quat_mat3t(q);
  ASSERTIFY(test_assert_mat3_eq(m3.raw, expected3));
  TEST_SUCCESS
}

TEST_IMPL(vec3s_one_init) {
  vec3s vec3_one   = GLMS_VEC3_ONE_INIT;
  vec3  vec3_one_a =  GLM_VEC3_ONE_INIT;
  test_assert_vec3_eq(vec3_one.raw, vec3_one_a);
  TEST_SUCCESS
}

TEST_IMPL(vec3s_zero_init) {
  vec3s vec3_zero   = GLMS_VEC3_ZERO_INIT;
  vec3  vec3_zero_a =  GLM_VEC3_ZERO_INIT;
  test_assert_vec3_eq(vec3_zero.raw, vec3_zero_a);
  TEST_SUCCESS
}

TEST_IMPL(vec4s_black_init) {
  vec4s vec4_black   = GLMS_VEC4_BLACK_INIT;
  vec4  vec4_black_a =  GLM_VEC4_BLACK_INIT;
  test_assert_vec4_eq(vec4_black.raw, vec4_black_a);
  TEST_SUCCESS
}

TEST_IMPL(vec4s_one_init) {
  vec4s vec4_one   = GLMS_VEC4_ONE_INIT;
  vec4  vec4_one_a =  GLM_VEC4_ONE_INIT;
  test_assert_vec4_eq(vec4_one.raw, vec4_one_a);
  TEST_SUCCESS
}

TEST_IMPL(vec4s_zero_init) {
  vec4s vec4_zero   = GLMS_VEC4_ZERO_INIT;
  vec4  vec4_zero_a =  GLM_VEC4_ZERO_INIT;
  test_assert_vec4_eq(vec4_zero.raw, vec4_zero_a);
  TEST_SUCCESS
}

TEST_IMPL(mat4s_spin) {
  mat4s m, result;
  mat4 expected = {{ 0.0f, 1.0f, 0.0f, 0.0f},
                   {-1.0f, 0.0f, 0.0f, 0.0f},
                   { 0.0f, 0.0f, 1.0f, 0.0f},
                   { 5.0f, 0.0f, 0.0f, 1.0f}};

  glm_translate_make(m.raw, (vec3){5.0f, 0.0f, 0.0f});
  result = glms_spin(m, GLM_PI_2f, (vec3s){{0.0f, 0.0f, 1.0f}});
  ASSERTIFY(test_assert_mat4_eq(result.raw, expected));
  ASSERTIFY(test_assert_mat4_eq(m.raw, (mat4){{1.0f, 0.0f, 0.0f, 0.0f},
                                           {0.0f, 1.0f, 0.0f, 0.0f},
                                           {0.0f, 0.0f, 1.0f, 0.0f},
                                           {5.0f, 0.0f, 0.0f, 1.0f}}));

  TEST_SUCCESS
}

TEST_IMPL(views_handed) {
  mat4s view;
  mat4  m, expected;
  vec3s eye = {{3.0f, -4.0f, 7.0f}}, dir = {{2.0f, 1.0f, 3.0f}};
  vec3s up = GLMS_YUP, target;

  glm_vec3_add(eye.raw, dir.raw, target.raw);

#define CHECK_VIEW(tag)                                                       \
  glmc_lookat_ ## tag(eye.raw, target.raw, up.raw, expected);                \
  view = glms_lookat_ ## tag(eye, target, up);                               \
  ASSERTIFY(test_assert_mat4_eq(view.raw, expected))                         \
  glmc_look_ ## tag(eye.raw, dir.raw, up.raw, m);                            \
  ASSERTIFY(test_assert_mat4_eq(m, expected))                                \
  view = glms_look_ ## tag(eye, dir, up);                                    \
  ASSERTIFY(test_assert_mat4_eq(view.raw, expected))                         \
  glmc_look_anyup_ ## tag(eye.raw, dir.raw, m);                              \
  view = glms_look_anyup_ ## tag(eye, dir);                                  \
  ASSERTIFY(test_assert_mat4_eq(view.raw, m))

  CHECK_VIEW(rh)
  CHECK_VIEW(lh)
  CHECK_VIEW(rh_no)
  CHECK_VIEW(rh_zo)
  CHECK_VIEW(lh_no)
  CHECK_VIEW(lh_zo)

#undef CHECK_VIEW

  TEST_SUCCESS
}

TEST_IMPL(quats_camera) {
  vec3s   eye = GLMS_VEC3_ZERO_INIT;
  vec3s   dir = GLMS_FORWARD, up = GLMS_YUP;
  versors q, qp;

  q = glms_quat_(for)(dir, up);
  ASSERTIFY(test_assert_quat_eq(q.raw, GLM_QUAT_IDENTITY))
  q  = glms_quat_(for_lh)(GLMS_FORWARD_LH, up);
  qp = glms_quat_(forp_lh)(eye, GLMS_FORWARD_LH, up);
  ASSERTIFY(test_assert_quat_eq(q.raw, GLM_QUAT_IDENTITY))
  ASSERTIFY(test_assert_quat_eq(q.raw, qp.raw))
  q  = glms_quat_(for_rh)(GLMS_FORWARD_RH, up);
  qp = glms_quat_(forp_rh)(eye, GLMS_FORWARD_RH, up);
  ASSERTIFY(test_assert_quat_eq(q.raw, GLM_QUAT_IDENTITY))
  ASSERTIFY(test_assert_quat_eq(q.raw, qp.raw))

  TEST_SUCCESS
}

TEST_IMPL(projects_clipspace) {
  mat4s m = GLMS_MAT4_IDENTITY_INIT;
  vec4s vp = {{13.0f, 27.0f, 640.0f, 320.0f}};
  vec3s p = {{333.0f, 187.0f, 0.25f}}, v, r;

  v = glms_unproject_no(p, m, vp);
  ASSERT(test_eq(v.raw[2], -0.5f))
  r = glms_unprojecti_no(p, m, vp);
  ASSERTIFY(test_assert_vec3_eq(v.raw, r.raw))
  r = glms_project_no(v, m, vp);
  ASSERTIFY(test_assert_vec3_eq(r.raw, p.raw))
  ASSERT(test_eq(glms_project_z_no(v, m), p.raw[2]))

  v = glms_unproject_zo(p, m, vp);
  ASSERT(test_eq(v.raw[2], 0.25f))
  r = glms_unprojecti_zo(p, m, vp);
  ASSERTIFY(test_assert_vec3_eq(v.raw, r.raw))
  r = glms_project_zo(v, m, vp);
  ASSERTIFY(test_assert_vec3_eq(r.raw, p.raw))
  ASSERT(test_eq(glms_project_z_zo(v, m), p.raw[2]))

  TEST_SUCCESS
}

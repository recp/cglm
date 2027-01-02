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

TEST_IMPL(GLM_PREFIX, frustum_clipspace) {
  mat4  proj[8], inv;
  vec4  planes[6], corners[8], split[4], v;
  vec3  box[2] = {{-0.1f, -0.1f, 0.0f}, {0.1f, 0.1f, 0.0f}};
  float x[] = {-1.0f, -1.0f,  1.0f,  1.0f};
  float y[] = {-1.0f,  1.0f,  1.0f, -1.0f};
  float sign, z;
  int   i, j, zo;

  glm_frustum_rh_no(-1, 3, -3, 1, 2, 10, proj[0]);
  glm_frustum_rh_zo(-1, 3, -3, 1, 2, 10, proj[1]);
  glm_frustum_lh_no(-1, 3, -3, 1, 2, 10, proj[2]);
  glm_frustum_lh_zo(-1, 3, -3, 1, 2, 10, proj[3]);
  glm_ortho_rh_no(-1, 3, -3, 1, 2, 10, proj[4]);
  glm_ortho_rh_zo(-1, 3, -3, 1, 2, 10, proj[5]);
  glm_ortho_lh_no(-1, 3, -3, 1, 2, 10, proj[6]);
  glm_ortho_lh_zo(-1, 3, -3, 1, 2, 10, proj[7]);

  for (i = 0; i < 8; i++) {
    zo   = i & 1;
    sign = (i & 2) ? 1.0f : -1.0f;
    glm_mat4_inv(proj[i], inv);
    if (zo) {
      GLM(frustum_planes_zo)(proj[i], planes);
      GLM(frustum_corners_zo)(inv, corners);
    } else {
      GLM(frustum_planes_no)(proj[i], planes);
      GLM(frustum_corners_no)(inv, corners);
    }

    for (j = 0; j < 6; j++)
      ASSERT(test_eq(glm_vec3_norm(planes[j]), 1.0f))

    ASSERT(test_eq(planes[GLM_NEAR][2], sign))
    ASSERT(test_eq(planes[GLM_NEAR][3], -2.0f))
    ASSERT(test_eq(planes[GLM_FAR][2], -sign))
    ASSERT(test_eq(planes[GLM_FAR][3], 10.0f))

    box[0][2] = box[1][2] = sign * 1.5f;
    ASSERT(!glm_aabb_frustum(box, planes))
    box[0][2] = box[1][2] = sign * 3.0f;
    ASSERT(glm_aabb_frustum(box, planes))
    box[0][2] = box[1][2] = sign * 11.0f;
    ASSERT(!glm_aabb_frustum(box, planes))

    GLM(frustum_corners_at)(corners, 4.0f, 8.0f, split);
    for (j = 0; j < 4; j++) {
      ASSERT(test_eq(split[j][2], sign * 6.0f))
      glm_mat4_mulv(proj[i], split[j], v);
      ASSERT(test_eq(v[0] / v[3], x[j]))
      ASSERT(test_eq(v[1] / v[3], y[j]))
    }

    for (j = 0; j < 8; j++) {
      z = j >= 4 ? 1.0f : (zo ? 0.0f : -1.0f);
      ASSERT(test_eq(corners[j][3], 1.0f))
      glm_mat4_mulv(proj[i], corners[j], v);
      ASSERT(test_eq(v[0] / v[3], x[j % 4]))
      ASSERT(test_eq(v[1] / v[3], y[j % 4]))
      ASSERT(test_eq(v[2] / v[3], z))
    }
  }

  TEST_SUCCESS
}

TEST_IMPL(GLM_PREFIX, frustum_defaults) {
  mat4 m = GLM_MAT4_IDENTITY_INIT;
  vec4 planes[6], corners[8], lb = GLM_CSCOORD_LBN;
  float z;

#if CGLM_CONFIG_CLIP_CONTROL & CGLM_CLIP_CONTROL_ZO_BIT
  z = 0.0f;
#else
  z = -1.0f;
#endif

  GLM(frustum_planes)(m, planes);
  GLM(frustum_corners)(m, corners);
  ASSERT(test_eq(planes[GLM_NEAR][3], -z))
  ASSERT(test_eq(corners[GLM_LBN][2], z))
  ASSERTIFY(test_assert_vec4_eq(corners[GLM_LBN], lb))
  ASSERT(test_eq(corners[GLM_RTF][2], 1.0f))

  TEST_SUCCESS
}

TEST_IMPL(GLM_PREFIX, frustum_box) {
  mat4 m = {
    {-2.0f, 0.5f,  1.0f, 0.0f},
    { 0.0f, 1.0f, -1.0f, 0.0f},
    { 1.0f, 2.0f,  0.5f, 0.0f},
    { 4.0f, 1.0f, -5.0f, 1.0f}
  };
  mat4 proj, inv;
  vec4 corners[8], v;
  vec3 box[2], min, max;
  int  i, j;

  glm_frustum_lh_zo(-1, 3, -3, 1, 2, 10, proj);
  glm_mat4_inv(proj, inv);
  glm_frustum_corners_zo(inv, corners);

  glm_vec3_broadcast(FLT_MAX, min);
  glm_vec3_broadcast(-FLT_MAX, max);
  for (i = 0; i < 8; i++) {
    glm_mat4_mulv(m, corners[i], v);
    for (j = 0; j < 3; j++) {
      min[j] = glm_min(min[j], v[j]);
      max[j] = glm_max(max[j], v[j]);
    }
  }

  GLM(frustum_box)(corners, m, box);
  ASSERTIFY(test_assert_vec3_eq(box[0], min))
  ASSERTIFY(test_assert_vec3_eq(box[1], max))

  TEST_SUCCESS
}

TEST_IMPL(GLM_PREFIX, frustum_infinite) {
  mat4 proj[4], inv;
  vec4 planes[6], corners[8], v;
  int  i, j;

  glm_perspective_infinite_rh_no(1.0f, 2.0f, 0.5f, proj[0]);
  glm_perspective_infinite_rh_zo(1.0f, 2.0f, 0.5f, proj[1]);
  glm_perspective_infinite_lh_no(1.0f, 2.0f, 0.5f, proj[2]);
  glm_perspective_infinite_lh_zo(1.0f, 2.0f, 0.5f, proj[3]);

  for (i = 0; i < 4; i++) {
    glm_mat4_inv(proj[i], inv);
    if (i & 1) {
      GLM(frustum_planes_zo)(proj[i], planes);
      GLM(frustum_corners_zo)(inv, corners);
    } else {
      GLM(frustum_planes_no)(proj[i], planes);
      GLM(frustum_corners_no)(inv, corners);
    }

    ASSERTIFY(test_assert_vec4_eq(planes[GLM_FAR], GLM_VEC4_ZERO))
    for (j = 0; j < 4; j++) {
      ASSERT(test_eq(corners[j][3], 1.0f))
      ASSERT(test_eq(corners[j + 4][3], 0.0f))
      glm_mat4_mulv(proj[i], corners[j + 4], v);
      ASSERT(test_eq(v[0] / v[3], j < 2 ? -1.0f : 1.0f))
      ASSERT(test_eq(v[1] / v[3], j == 1 || j == 2 ? 1.0f : -1.0f))
      ASSERT(test_eq(v[2] / v[3], 1.0f))
    }
  }

  /* Verify plane normalization edge cases: below/at FLT_EPSILON and zero */
  {
    mat4 deg;
    vec4 deg_planes[6];
    vec4 ref_planes[6];
    mat4 t;

    glm_mat4_zero(deg);
    GLM(frustum_planes_no)(deg, deg_planes);
    for (j = 0; j < 6; j++)
      ASSERTIFY(test_assert_vec4_eq(deg_planes[j], GLM_VEC4_ZERO))

    /* Normal lengths bracketing FLT_EPSILON across planes 0..5 */
    deg[0][0] = FLT_EPSILON * 0.5f;  /* left/right norm < FLT_EPSILON */
    deg[1][1] = FLT_EPSILON;         /* bottom/top norm == FLT_EPSILON */
    deg[2][2] = FLT_EPSILON * 2.0f;  /* near/far norm > FLT_EPSILON */
    deg[3][0] = 1.0f;
    deg[3][1] = 2.0f;
    deg[3][2] = 3.0f;
    deg[3][3] = 0.0f;

    GLM(frustum_planes_no)(deg, deg_planes);
    glm_mat4_transpose_to(deg, t);
    glm_vec4_add(t[3], t[0], ref_planes[0]);
    glm_vec4_sub(t[3], t[0], ref_planes[1]);
    glm_vec4_add(t[3], t[1], ref_planes[2]);
    glm_vec4_sub(t[3], t[1], ref_planes[3]);
    glm_vec4_add(t[3], t[2], ref_planes[4]);
    glm_vec4_sub(t[3], t[2], ref_planes[5]);
    for (j = 0; j < 6; j++) {
      glm_plane_normalize(ref_planes[j]);
      ASSERTIFY(test_assert_vec4_eq(deg_planes[j], ref_planes[j]))
    }

    /* Check ZO near-plane copy and far-plane sub with asymmetric matrix */
    deg[0][3] = 0.25f;
    deg[1][3] = -0.5f;
    deg[2][3] = 0.75f;
    deg[2][2] = 1.5f;
    deg[3][3] = 1.0f;
    GLM(frustum_planes_zo)(deg, deg_planes);
    glm_mat4_transpose_to(deg, t);
    glm_vec4_add(t[3], t[0], ref_planes[0]);
    glm_vec4_sub(t[3], t[0], ref_planes[1]);
    glm_vec4_add(t[3], t[1], ref_planes[2]);
    glm_vec4_sub(t[3], t[1], ref_planes[3]);
    glm_vec4_copy(t[2], ref_planes[4]);
    glm_vec4_sub(t[3], t[2], ref_planes[5]);
    for (j = 0; j < 6; j++) {
      glm_plane_normalize(ref_planes[j]);
      ASSERTIFY(test_assert_vec4_eq(deg_planes[j], ref_planes[j]))
    }

    /* Check non-standard nearZ (e.g. -0.5f) against generic clip-corner path */
    {
      vec4 custom_cs[8] = {
        {-1.0f, -1.0f, -0.5f, 1.0f},
        {-1.0f,  1.0f, -0.5f, 1.0f},
        { 1.0f,  1.0f, -0.5f, 1.0f},
        { 1.0f, -1.0f, -0.5f, 1.0f},
        {-1.0f, -1.0f,  1.0f, 1.0f},
        {-1.0f,  1.0f,  1.0f, 1.0f},
        { 1.0f,  1.0f,  1.0f, 1.0f},
        { 1.0f, -1.0f,  1.0f, 1.0f}
      };
      vec4 c_z[8], c_ref[8];

      glm_mat4_inv(proj[0], inv);
      glm_frustum_corners_z(inv, -0.5f, c_z);
      glm_frustum_corners_from_clip(inv, custom_cs, c_ref);
      for (j = 0; j < 8; j++)
        ASSERTIFY(test_assert_vec4_eq(c_z[j], c_ref[j]))
    }
  }

  TEST_SUCCESS
}

/*
 * Copyright (c), Recep Aslantas.
 *
 * MIT License (MIT), http://opensource.org/licenses/MIT
 * Full license can be found in the LICENSE file
 */

#ifndef cglm_frustum_h
#define cglm_frustum_h

#include "common.h"
#include "plane.h"
#include "vec3.h"
#include "vec4.h"
#include "mat4.h"

#define GLM_LBN 0 /* left  bottom near */
#define GLM_LTN 1 /* left  top    near */
#define GLM_RTN 2 /* right top    near */
#define GLM_RBN 3 /* right bottom near */

#define GLM_LBF 4 /* left  bottom far  */
#define GLM_LTF 5 /* left  top    far  */
#define GLM_RTF 6 /* right top    far  */
#define GLM_RBF 7 /* right bottom far  */

#define GLM_LEFT   0
#define GLM_RIGHT  1
#define GLM_BOTTOM 2
#define GLM_TOP    3
#define GLM_NEAR   4
#define GLM_FAR    5

/* you can override clip space coords
   but you have to provide all with same name
   e.g.: define GLM_CSCOORD_LBN {0.0f, 0.0f, 1.0f, 1.0f} */
#ifndef GLM_CUSTOM_CLIPSPACE

#if CGLM_CONFIG_CLIP_CONTROL & CGLM_CLIP_CONTROL_ZO_BIT
#  define GLM_CSCOORD_NEAR_Z  0.0f
#else
#  define GLM_CSCOORD_NEAR_Z -1.0f
#endif

/* near */
#define GLM_CSCOORD_LBN {-1.0f, -1.0f, GLM_CSCOORD_NEAR_Z, 1.0f}
#define GLM_CSCOORD_LTN {-1.0f,  1.0f, GLM_CSCOORD_NEAR_Z, 1.0f}
#define GLM_CSCOORD_RTN { 1.0f,  1.0f, GLM_CSCOORD_NEAR_Z, 1.0f}
#define GLM_CSCOORD_RBN { 1.0f, -1.0f, GLM_CSCOORD_NEAR_Z, 1.0f}

/* far */
#define GLM_CSCOORD_LBF {-1.0f, -1.0f,  1.0f, 1.0f}
#define GLM_CSCOORD_LTF {-1.0f,  1.0f,  1.0f, 1.0f}
#define GLM_CSCOORD_RTF { 1.0f,  1.0f,  1.0f, 1.0f}
#define GLM_CSCOORD_RBF { 1.0f, -1.0f,  1.0f, 1.0f}

#endif

CGLM_INLINE
void
glm_frustum_planes_impl(CGLM_CONST mat4 m, bool zo, vec4 dest[6]) {
#if defined(__wasm__) && defined(__wasm_simd128__)
  glmm_128 c0, c1, c2, c3, hi01, hi23, r2, r3;
  glmm_128 nx, ny, nz, nw, n2, norm, inv, small;
  glmm_128 p4, p5, t0, t1, t0hi, n2b, normb, invb, smallb;
  glmm_128 ones, eps, pnpn;

  c0 = glmm_load(m[0]);
  c1 = glmm_load(m[1]);
  c2 = glmm_load(m[2]);
  c3 = glmm_load(m[3]);

  pnpn = glmm_float32x4_SIGNMASK_PNPN;
  ones = wasm_f32x4_const_splat(1.0f);
  eps  = wasm_f32x4_splat(FLT_EPSILON);

  /* Form planes 0..3 directly in SoA (nx, ny, nz, nw) from columns of m */
  nx = wasm_f32x4_add(glmm_splat_w(c0),
                      wasm_v128_xor(glmm_shuff1(c0, 1, 1, 0, 0), pnpn));
  ny = wasm_f32x4_add(glmm_splat_w(c1),
                      wasm_v128_xor(glmm_shuff1(c1, 1, 1, 0, 0), pnpn));
  nz = wasm_f32x4_add(glmm_splat_w(c2),
                      wasm_v128_xor(glmm_shuff1(c2, 1, 1, 0, 0), pnpn));
  nw = wasm_f32x4_add(glmm_splat_w(c3),
                      wasm_v128_xor(glmm_shuff1(c3, 1, 1, 0, 0), pnpn));

  n2 = wasm_f32x4_add(wasm_f32x4_add(wasm_f32x4_mul(nx, nx),
                                     wasm_f32x4_mul(ny, ny)),
                      wasm_f32x4_mul(nz, nz));

  /* Extract rows 2 and 3 for near/far planes 4..5 */
  hi01 = wasm_i32x4_shuffle(c0, c1, 2, 6, 3, 7);
  hi23 = wasm_i32x4_shuffle(c2, c3, 2, 6, 3, 7);
  r2   = wasm_i32x4_shuffle(hi01, hi23, 0, 1, 4, 5);
  r3   = wasm_i32x4_shuffle(hi01, hi23, 2, 3, 6, 7);

  p4 = zo ? r2 : wasm_f32x4_add(r3, r2);
  p5 = wasm_f32x4_sub(r3, r2);

  t0   = wasm_i32x4_shuffle(p4, p5, 0, 4, 1, 5);
  t1   = wasm_i32x4_shuffle(p4, p5, 2, 6, 3, 7);
  t0hi = glmm_shuff1(t0, 3, 2, 3, 2);
  n2b  = wasm_f32x4_add(wasm_f32x4_add(wasm_f32x4_mul(t0, t0),
                                       wasm_f32x4_mul(t0hi, t0hi)),
                        wasm_f32x4_mul(t1, t1));

  norm  = wasm_f32x4_sqrt(n2);
  normb = wasm_f32x4_sqrt(n2b);

  inv  = wasm_f32x4_div(ones, norm);
  invb = wasm_f32x4_div(ones, normb);

  small  = wasm_f32x4_lt(norm, eps);
  smallb = wasm_f32x4_lt(normb, eps);

  nx = wasm_v128_andnot(wasm_f32x4_mul(nx, inv), small);
  ny = wasm_v128_andnot(wasm_f32x4_mul(ny, inv), small);
  nz = wasm_v128_andnot(wasm_f32x4_mul(nz, inv), small);
  nw = wasm_v128_andnot(wasm_f32x4_mul(nw, inv), small);
  glmm_transpose4_wasm(&nx, &ny, &nz, &nw);

  glmm_store(dest[0], nx);
  glmm_store(dest[1], ny);
  glmm_store(dest[2], nz);
  glmm_store(dest[3], nw);

  glmm_store(dest[4], wasm_v128_andnot(wasm_f32x4_mul(p4, glmm_splat_x(invb)),
                                       glmm_splat_x(smallb)));
  glmm_store(dest[5], wasm_v128_andnot(wasm_f32x4_mul(p5, glmm_splat_y(invb)),
                                       glmm_splat_y(smallb)));
#elif defined(__SSE__) || defined(__SSE2__)
  __m128 c0, c1, c2, c3, hi01, hi23, r2, r3;
  __m128 nx, ny, nz, nw, n2, norm, inv, keep;
  __m128 p4, p5, t0, t1, t0hi, n2b, normb, invb, keepb;
  __m128 ones, eps, sign;

  c0 = glmm_load(m[0]);
  c1 = glmm_load(m[1]);
  c2 = glmm_load(m[2]);
  c3 = glmm_load(m[3]);

  sign = glmm_float32x4_SIGNMASK_NPNP;
  ones = glmm_set1_rval(1.0f);
  eps  = glmm_set1_rval(FLT_EPSILON);

  /* Form planes 0..3 directly in SoA (nx, ny, nz, nw) from columns of m */
  nx = _mm_add_ps(glmm_splat_w(c0),
                  _mm_xor_ps(glmm_shuff1(c0, 1, 1, 0, 0), sign));
  ny = _mm_add_ps(glmm_splat_w(c1),
                  _mm_xor_ps(glmm_shuff1(c1, 1, 1, 0, 0), sign));
  nz = _mm_add_ps(glmm_splat_w(c2),
                  _mm_xor_ps(glmm_shuff1(c2, 1, 1, 0, 0), sign));
  nw = _mm_add_ps(glmm_splat_w(c3),
                  _mm_xor_ps(glmm_shuff1(c3, 1, 1, 0, 0), sign));

  n2 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(nx, nx), _mm_mul_ps(ny, ny)),
                  _mm_mul_ps(nz, nz));

  /* Extract rows 2 and 3 for near/far planes 4..5 */
  hi01 = _mm_unpackhi_ps(c0, c1);
  hi23 = _mm_unpackhi_ps(c2, c3);
  r2   = _mm_movelh_ps(hi01, hi23);
  r3   = _mm_movehl_ps(hi23, hi01);

  p4 = zo ? r2 : _mm_add_ps(r3, r2);
  p5 = _mm_sub_ps(r3, r2);

  t0   = _mm_unpacklo_ps(p4, p5);
  t1   = _mm_unpackhi_ps(p4, p5);
  t0hi = _mm_movehl_ps(t0, t0);
  n2b  = _mm_add_ps(_mm_add_ps(_mm_mul_ps(t0, t0), _mm_mul_ps(t0hi, t0hi)),
                    _mm_mul_ps(t1, t1));

  /* Overlap both independent SIMD sqrt/div chains */
  norm  = _mm_sqrt_ps(n2);
  normb = _mm_sqrt_ps(n2b);

  inv  = _mm_div_ps(ones, norm);
  invb = _mm_div_ps(ones, normb);

  /* cmpnlt is !(norm < FLT_EPSILON), matching glm_plane_normalize on NaN */
  keep  = _mm_cmpnlt_ps(norm, eps);
  keepb = _mm_cmpnlt_ps(normb, eps);

  nx = _mm_and_ps(_mm_mul_ps(nx, inv), keep);
  ny = _mm_and_ps(_mm_mul_ps(ny, inv), keep);
  nz = _mm_and_ps(_mm_mul_ps(nz, inv), keep);
  nw = _mm_and_ps(_mm_mul_ps(nw, inv), keep);
  _MM_TRANSPOSE4_PS(nx, ny, nz, nw);

  glmm_store(dest[0], nx);
  glmm_store(dest[1], ny);
  glmm_store(dest[2], nz);
  glmm_store(dest[3], nw);

  glmm_store(dest[4], _mm_and_ps(_mm_mul_ps(p4, glmm_splat_x(invb)),
                                 glmm_splat_x(keepb)));
  glmm_store(dest[5], _mm_and_ps(_mm_mul_ps(p5, glmm_splat_y(invb)),
                                 glmm_splat_y(keepb)));
#elif defined(CGLM_NEON_FP) && CGLM_ARM64
  float32x4_t   c0, c1, c2, c3, hi01, hi23, r2, r3;
  float32x4_t   nx, ny, nz, nw, n2, norm, inv;
  float32x4_t   p4, p5, t0, t1, t0hi, n2b, normb, invb;
  float32x4_t   ones, eps;
  float32x4_t   pnpn = glmm_float32x4_SIGNMASK_PNPN;
  uint32x4_t    small, smallb;
  float32x4x4_t out4;

  c0 = glmm_load(m[0]);
  c1 = glmm_load(m[1]);
  c2 = glmm_load(m[2]);
  c3 = glmm_load(m[3]);

  ones = vdupq_n_f32(1.0f);
  eps  = vdupq_n_f32(FLT_EPSILON);

  /* Form planes 0..3 directly in SoA (nx, ny, nz, nw) from columns of m */
  nx = vaddq_f32(glmm_splat_w(c0), glmm_xor(vzip1q_f32(c0, c0), pnpn));
  ny = vaddq_f32(glmm_splat_w(c1), glmm_xor(vzip1q_f32(c1, c1), pnpn));
  nz = vaddq_f32(glmm_splat_w(c2), glmm_xor(vzip1q_f32(c2, c2), pnpn));
  nw = vaddq_f32(glmm_splat_w(c3), glmm_xor(vzip1q_f32(c3, c3), pnpn));

  n2 = vaddq_f32(vaddq_f32(vmulq_f32(nx, nx), vmulq_f32(ny, ny)),
                 vmulq_f32(nz, nz));

  /* Extract rows 2 and 3 for near/far planes 4..5 */
  hi01 = vzip2q_f32(c0, c1);
  hi23 = vzip2q_f32(c2, c3);
  r2   = glmm_combine_ll(hi01, hi23);
  r3   = glmm_combine_hh(hi01, hi23);

  p4 = zo ? r2 : vaddq_f32(r3, r2);
  p5 = vsubq_f32(r3, r2);

  t0   = vzip1q_f32(p4, p5);
  t1   = vzip2q_f32(p4, p5);
  t0hi = glmm_combine_hh(t0, t0);
  n2b  = vaddq_f32(vaddq_f32(vmulq_f32(t0, t0), vmulq_f32(t0hi, t0hi)),
                   vmulq_f32(t1, t1));

  norm  = vsqrtq_f32(n2);
  normb = vsqrtq_f32(n2b);

  inv  = vdivq_f32(ones, norm);
  invb = vdivq_f32(ones, normb);

  small  = vcltq_f32(norm, eps);
  smallb = vcltq_f32(normb, eps);

  out4.val[0] = vreinterpretq_f32_u32(
                  vbicq_u32(vreinterpretq_u32_f32(vmulq_f32(nx, inv)), small));
  out4.val[1] = vreinterpretq_f32_u32(
                  vbicq_u32(vreinterpretq_u32_f32(vmulq_f32(ny, inv)), small));
  out4.val[2] = vreinterpretq_f32_u32(
                  vbicq_u32(vreinterpretq_u32_f32(vmulq_f32(nz, inv)), small));
  out4.val[3] = vreinterpretq_f32_u32(
                  vbicq_u32(vreinterpretq_u32_f32(vmulq_f32(nw, inv)), small));
  vst4q_f32(dest[0], out4);

  p4 = vreinterpretq_f32_u32(
         vbicq_u32(vreinterpretq_u32_f32(vmulq_laneq_f32(p4, invb, 0)),
                   vdupq_laneq_u32(smallb, 0)));
  p5 = vreinterpretq_f32_u32(
         vbicq_u32(vreinterpretq_u32_f32(vmulq_laneq_f32(p5, invb, 1)),
                   vdupq_laneq_u32(smallb, 1)));

  glmm_store(dest[4], p4);
  glmm_store(dest[5], p5);
#else
  mat4 t;

  glm_mat4_transpose_to(m, t);

  glm_vec4_add(t[3], t[0], dest[0]); /* left   */
  glm_vec4_sub(t[3], t[0], dest[1]); /* right  */
  glm_vec4_add(t[3], t[1], dest[2]); /* bottom */
  glm_vec4_sub(t[3], t[1], dest[3]); /* top    */

  if (zo)
    glm_vec4_copy(t[2], dest[GLM_NEAR]);
  else
    glm_vec4_add(t[3], t[2], dest[GLM_NEAR]);

  glm_vec4_sub(t[3], t[2], dest[5]); /* far    */

  glm_plane_normalize(dest[0]);
  glm_plane_normalize(dest[1]);
  glm_plane_normalize(dest[2]);
  glm_plane_normalize(dest[3]);
  glm_plane_normalize(dest[4]);
  glm_plane_normalize(dest[5]);
#endif
}

CGLM_INLINE
void
glm_frustum_planes_no(CGLM_CONST mat4 m, vec4 dest[6]) {
  glm_frustum_planes_impl(m, false, dest);
}

CGLM_INLINE
void
glm_frustum_planes_zo(CGLM_CONST mat4 m, vec4 dest[6]) {
  glm_frustum_planes_impl(m, true, dest);
}

/*!
 * @brief extracts view frustum planes
 *
 * planes' space:
 *  1- if m = proj:     View Space
 *  2- if m = viewProj: World Space
 *  3- if m = MVP:      Object Space
 *
 * You probably want to extract planes in world space so use viewProj as m
 * Computing viewProj:
 *   glm_mat4_mul(proj, view, viewProj);
 *
 * Extracted planes order: [left, right, bottom, top, near, far]
 *
 * @param[in]  m    matrix (see brief)
 * @param[out] dest extracted view frustum planes (see brief)
 */
CGLM_INLINE
void
glm_frustum_planes(CGLM_CONST mat4 m, vec4 dest[6]) {
#if CGLM_CONFIG_CLIP_CONTROL & CGLM_CLIP_CONTROL_ZO_BIT
  glm_frustum_planes_zo(m, dest);
#else
  glm_frustum_planes_no(m, dest);
#endif
}

CGLM_INLINE
void
glm_frustum_corners_from_clip(CGLM_CONST mat4 invMat,
                              CGLM_CONST vec4 csCoords[8],
                              vec4 dest[8]) {
  vec4 c[8], w, ones = GLM_VEC4_ONE_INIT;
  int  i;

  glm_mat4_mulv(invMat, csCoords[0], c[0]);
  glm_mat4_mulv(invMat, csCoords[1], c[1]);
  glm_mat4_mulv(invMat, csCoords[2], c[2]);
  glm_mat4_mulv(invMat, csCoords[3], c[3]);
  glm_mat4_mulv(invMat, csCoords[4], c[4]);
  glm_mat4_mulv(invMat, csCoords[5], c[5]);
  glm_mat4_mulv(invMat, csCoords[6], c[6]);
  glm_mat4_mulv(invMat, csCoords[7], c[7]);

  for (i = 0; i < 8; i += 4) {
    w[0] = c[i][3] == 0.0f ? 1.0f : c[i][3];
    w[1] = c[i + 1][3] == 0.0f ? 1.0f : c[i + 1][3];
    w[2] = c[i + 2][3] == 0.0f ? 1.0f : c[i + 2][3];
    w[3] = c[i + 3][3] == 0.0f ? 1.0f : c[i + 3][3];

    glm_vec4_div(ones, w, w);
    glm_vec4_scale(c[i], w[0], dest[i]);
    glm_vec4_scale(c[i + 1], w[1], dest[i + 1]);
    glm_vec4_scale(c[i + 2], w[2], dest[i + 2]);
    glm_vec4_scale(c[i + 3], w[3], dest[i + 3]);
  }
}

CGLM_INLINE
void
glm_frustum_corners_z(CGLM_CONST mat4 invMat, float nearZ, vec4 dest[8]) {
#if defined(__wasm__) && defined(__wasm_simd128__)
  glmm_128 m0, m1, m2, m3;
  glmm_128 z0, z1, z0m, z0p, z1m, z1p;
  glmm_128 c0, c1, c2, c3, c4, c5, c6, c7;
  glmm_128 zero, ones, w0, w1, iw0, iw1;

  m0 = glmm_load(invMat[0]);
  m1 = glmm_load(invMat[1]);
  m2 = glmm_load(invMat[2]);
  m3 = glmm_load(invMat[3]);

  if (nearZ == -1.0f)
    z0 = wasm_f32x4_sub(m3, m2);
  else if (nearZ == 0.0f)
    z0 = m3;
  else
    z0 = glmm_fmadd(m2, wasm_f32x4_splat(nearZ), m3);
  z1 = wasm_f32x4_add(m3, m2);

  z0m = wasm_f32x4_sub(z0, m1);
  z0p = wasm_f32x4_add(z0, m1);
  z1m = wasm_f32x4_sub(z1, m1);
  z1p = wasm_f32x4_add(z1, m1);

  c0 = wasm_f32x4_sub(z0m, m0);
  c1 = wasm_f32x4_sub(z0p, m0);
  c2 = wasm_f32x4_add(z0p, m0);
  c3 = wasm_f32x4_add(z0m, m0);

  c4 = wasm_f32x4_sub(z1m, m0);
  c5 = wasm_f32x4_sub(z1p, m0);
  c6 = wasm_f32x4_add(z1p, m0);
  c7 = wasm_f32x4_add(z1m, m0);

  w0 = wasm_i32x4_shuffle(wasm_i32x4_shuffle(c0, c1, 3, 7, 3, 7),
                          wasm_i32x4_shuffle(c2, c3, 3, 7, 3, 7),
                          0, 1, 4, 5);
  w1 = wasm_i32x4_shuffle(wasm_i32x4_shuffle(c4, c5, 3, 7, 3, 7),
                          wasm_i32x4_shuffle(c6, c7, 3, 7, 3, 7),
                          0, 1, 4, 5);

  zero = wasm_f32x4_const_splat(0.0f);
  ones = wasm_f32x4_const_splat(1.0f);

  w0  = wasm_v128_bitselect(ones, w0, wasm_f32x4_eq(w0, zero));
  w1  = wasm_v128_bitselect(ones, w1, wasm_f32x4_eq(w1, zero));
  iw0 = wasm_f32x4_div(ones, w0);
  iw1 = wasm_f32x4_div(ones, w1);

  glmm_store(dest[0], wasm_f32x4_mul(c0, glmm_splat_x(iw0)));
  glmm_store(dest[1], wasm_f32x4_mul(c1, glmm_splat_y(iw0)));
  glmm_store(dest[2], wasm_f32x4_mul(c2, glmm_splat_z(iw0)));
  glmm_store(dest[3], wasm_f32x4_mul(c3, glmm_splat_w(iw0)));

  glmm_store(dest[4], wasm_f32x4_mul(c4, glmm_splat_x(iw1)));
  glmm_store(dest[5], wasm_f32x4_mul(c5, glmm_splat_y(iw1)));
  glmm_store(dest[6], wasm_f32x4_mul(c6, glmm_splat_z(iw1)));
  glmm_store(dest[7], wasm_f32x4_mul(c7, glmm_splat_w(iw1)));
#elif defined(__SSE__) || defined(__SSE2__)
  __m128 m0, m1, m2, m3;
  __m128 z0, z1, z0m, z0p, z1m, z1p;
  __m128 c0, c1, c2, c3, c4, c5, c6, c7;
  __m128 zero, ones, w0, w1, msk0, msk1, iw0, iw1;

  m0 = glmm_load(invMat[0]);
  m1 = glmm_load(invMat[1]);
  m2 = glmm_load(invMat[2]);
  m3 = glmm_load(invMat[3]);

  if (nearZ == -1.0f)
    z0 = _mm_sub_ps(m3, m2);
  else if (nearZ == 0.0f)
    z0 = m3;
  else
    z0 = glmm_fmadd(m2, glmm_set1_rval(nearZ), m3);
  z1 = _mm_add_ps(m3, m2);

  z0m = _mm_sub_ps(z0, m1);
  z0p = _mm_add_ps(z0, m1);
  z1m = _mm_sub_ps(z1, m1);
  z1p = _mm_add_ps(z1, m1);

  c0 = _mm_sub_ps(z0m, m0);
  c1 = _mm_sub_ps(z0p, m0);
  c2 = _mm_add_ps(z0p, m0);
  c3 = _mm_add_ps(z0m, m0);

  c4 = _mm_sub_ps(z1m, m0);
  c5 = _mm_sub_ps(z1p, m0);
  c6 = _mm_add_ps(z1p, m0);
  c7 = _mm_add_ps(z1m, m0);

  w0 = _mm_shuffle_ps(_mm_unpackhi_ps(c0, c1), _mm_unpackhi_ps(c2, c3),
                      _MM_SHUFFLE(3, 2, 3, 2));
  w1 = _mm_shuffle_ps(_mm_unpackhi_ps(c4, c5), _mm_unpackhi_ps(c6, c7),
                      _MM_SHUFFLE(3, 2, 3, 2));

  zero = _mm_setzero_ps();
  ones = glmm_set1_rval(1.0f);

  msk0 = _mm_cmpeq_ps(w0, zero);
  msk1 = _mm_cmpeq_ps(w1, zero);
  w0   = _mm_or_ps(_mm_and_ps(msk0, ones), _mm_andnot_ps(msk0, w0));
  w1   = _mm_or_ps(_mm_and_ps(msk1, ones), _mm_andnot_ps(msk1, w1));

  iw0 = _mm_div_ps(ones, w0);
  iw1 = _mm_div_ps(ones, w1);

  glmm_store(dest[0], _mm_mul_ps(c0, glmm_splat_x(iw0)));
  glmm_store(dest[1], _mm_mul_ps(c1, glmm_splat_y(iw0)));
  glmm_store(dest[2], _mm_mul_ps(c2, glmm_splat_z(iw0)));
  glmm_store(dest[3], _mm_mul_ps(c3, glmm_splat_w(iw0)));

  glmm_store(dest[4], _mm_mul_ps(c4, glmm_splat_x(iw1)));
  glmm_store(dest[5], _mm_mul_ps(c5, glmm_splat_y(iw1)));
  glmm_store(dest[6], _mm_mul_ps(c6, glmm_splat_z(iw1)));
  glmm_store(dest[7], _mm_mul_ps(c7, glmm_splat_w(iw1)));
#elif defined(CGLM_NEON_FP) && CGLM_ARM64
  float32x4_t m0, m1, m2, m3, nm0;
  float32x4_t xy0, xy1, xy2, xy3;
  float32x4_t c0, c1, c2, c3, c4, c5, c6, c7;
  float32x4_t ones, w0, w1, iw0, iw1;

  m0 = glmm_load(invMat[0]);
  m1 = glmm_load(invMat[1]);
  m2 = glmm_load(invMat[2]);
  m3 = glmm_load(invMat[3]);

  /* Match glm_mat4_mulv_neon column order: ((+-m0 +- m1) + m2*z) + m3 */
  nm0 = vnegq_f32(m0);
  xy0 = vsubq_f32(nm0, m1);
  xy1 = vaddq_f32(nm0, m1);
  xy2 = vaddq_f32(m0, m1);
  xy3 = vsubq_f32(m0, m1);

  if (nearZ == -1.0f) {
    c0 = vaddq_f32(vsubq_f32(xy0, m2), m3);
    c1 = vaddq_f32(vsubq_f32(xy1, m2), m3);
    c2 = vaddq_f32(vsubq_f32(xy2, m2), m3);
    c3 = vaddq_f32(vsubq_f32(xy3, m2), m3);
  } else if (nearZ == 0.0f) {
    c0 = vaddq_f32(xy0, m3);
    c1 = vaddq_f32(xy1, m3);
    c2 = vaddq_f32(xy2, m3);
    c3 = vaddq_f32(xy3, m3);
  } else {
    float32x4_t mz = vmulq_f32(m2, vdupq_n_f32(nearZ));
    c0 = vaddq_f32(vaddq_f32(xy0, mz), m3);
    c1 = vaddq_f32(vaddq_f32(xy1, mz), m3);
    c2 = vaddq_f32(vaddq_f32(xy2, mz), m3);
    c3 = vaddq_f32(vaddq_f32(xy3, mz), m3);
  }

  c4 = vaddq_f32(vaddq_f32(xy0, m2), m3);
  c5 = vaddq_f32(vaddq_f32(xy1, m2), m3);
  c6 = vaddq_f32(vaddq_f32(xy2, m2), m3);
  c7 = vaddq_f32(vaddq_f32(xy3, m2), m3);

  w0 = glmm_combine_hh(vzip2q_f32(c0, c1), vzip2q_f32(c2, c3));
  w1 = glmm_combine_hh(vzip2q_f32(c4, c5), vzip2q_f32(c6, c7));

  ones = vdupq_n_f32(1.0f);
  w0   = vbslq_f32(vceqzq_f32(w0), ones, w0);
  w1   = vbslq_f32(vceqzq_f32(w1), ones, w1);
  iw0  = vdivq_f32(ones, w0);
  iw1  = vdivq_f32(ones, w1);

  glmm_store(dest[0], vmulq_laneq_f32(c0, iw0, 0));
  glmm_store(dest[1], vmulq_laneq_f32(c1, iw0, 1));
  glmm_store(dest[2], vmulq_laneq_f32(c2, iw0, 2));
  glmm_store(dest[3], vmulq_laneq_f32(c3, iw0, 3));

  glmm_store(dest[4], vmulq_laneq_f32(c4, iw1, 0));
  glmm_store(dest[5], vmulq_laneq_f32(c5, iw1, 1));
  glmm_store(dest[6], vmulq_laneq_f32(c6, iw1, 2));
  glmm_store(dest[7], vmulq_laneq_f32(c7, iw1, 3));
#else
  vec4 m0, m1, m2, m3, nm0, mz;
  vec4 xy0, xy1, xy2, xy3;
  vec4 c[8], w, ones = GLM_VEC4_ONE_INIT;
  int  i;

  glm_vec4_copy(invMat[0], m0);
  glm_vec4_copy(invMat[1], m1);
  glm_vec4_copy(invMat[2], m2);
  glm_vec4_copy(invMat[3], m3);

  /* Match scalar glm_mat4_mulv column order: ((+-m0 +- m1) + m2*z) + m3 */
  glm_vec4_negate_to(m0, nm0);
  glm_vec4_sub(nm0, m1, xy0);
  glm_vec4_add(nm0, m1, xy1);
  glm_vec4_add(m0,  m1, xy2);
  glm_vec4_sub(m0,  m1, xy3);

  if (nearZ == -1.0f) {
    glm_vec4_sub(xy0, m2, c[0]); glm_vec4_add(c[0], m3, c[0]);
    glm_vec4_sub(xy1, m2, c[1]); glm_vec4_add(c[1], m3, c[1]);
    glm_vec4_sub(xy2, m2, c[2]); glm_vec4_add(c[2], m3, c[2]);
    glm_vec4_sub(xy3, m2, c[3]); glm_vec4_add(c[3], m3, c[3]);
  } else if (nearZ == 0.0f) {
    glm_vec4_add(xy0, m3, c[0]);
    glm_vec4_add(xy1, m3, c[1]);
    glm_vec4_add(xy2, m3, c[2]);
    glm_vec4_add(xy3, m3, c[3]);
  } else {
    glm_vec4_scale(m2, nearZ, mz);
    glm_vec4_add(xy0, mz, c[0]); glm_vec4_add(c[0], m3, c[0]);
    glm_vec4_add(xy1, mz, c[1]); glm_vec4_add(c[1], m3, c[1]);
    glm_vec4_add(xy2, mz, c[2]); glm_vec4_add(c[2], m3, c[2]);
    glm_vec4_add(xy3, mz, c[3]); glm_vec4_add(c[3], m3, c[3]);
  }

  glm_vec4_add(xy0, m2, c[4]); glm_vec4_add(c[4], m3, c[4]);
  glm_vec4_add(xy1, m2, c[5]); glm_vec4_add(c[5], m3, c[5]);
  glm_vec4_add(xy2, m2, c[6]); glm_vec4_add(c[6], m3, c[6]);
  glm_vec4_add(xy3, m2, c[7]); glm_vec4_add(c[7], m3, c[7]);

  for (i = 0; i < 8; i += 4) {
    w[0] = c[i][3] == 0.0f ? 1.0f : c[i][3];
    w[1] = c[i + 1][3] == 0.0f ? 1.0f : c[i + 1][3];
    w[2] = c[i + 2][3] == 0.0f ? 1.0f : c[i + 2][3];
    w[3] = c[i + 3][3] == 0.0f ? 1.0f : c[i + 3][3];

    glm_vec4_div(ones, w, w);
    glm_vec4_scale(c[i], w[0], dest[i]);
    glm_vec4_scale(c[i + 1], w[1], dest[i + 1]);
    glm_vec4_scale(c[i + 2], w[2], dest[i + 2]);
    glm_vec4_scale(c[i + 3], w[3], dest[i + 3]);
  }
#endif
}

CGLM_INLINE
void
glm_frustum_corners_no(CGLM_CONST mat4 invMat, vec4 dest[8]) {
  glm_frustum_corners_z(invMat, -1.0f, dest);
}

CGLM_INLINE
void
glm_frustum_corners_zo(CGLM_CONST mat4 invMat, vec4 dest[8]) {
  glm_frustum_corners_z(invMat, 0.0f, dest);
}

/*!
 * @brief extracts view frustum corners using clip-space coordinates
 *
 * corners' space:
 *  1- if m = invViewProj: World Space
 *  2- if m = invMVP:      Object Space
 *
 * You probably want to extract corners in world space so use invViewProj
 * Computing invViewProj:
 *   glm_mat4_mul(proj, view, viewProj);
 *   ...
 *   glm_mat4_inv(viewProj, invViewProj);
 *
 * if you have a near coord at i index, you can get its far coord by i + 4
 *
 * Find center coordinates:
 *   for (i = 0; i < 4; i++) {
 *     glm_vec3_center(corners[i], corners[i + 4], centerCorners[i]);
 *   }
 *
 * @param[in]  invMat matrix (see brief)
 * @param[out] dest   extracted view frustum corners (see brief)
 */
CGLM_INLINE
void
glm_frustum_corners(CGLM_CONST mat4 invMat, vec4 dest[8]) {
#ifdef GLM_CUSTOM_CLIPSPACE
  vec4 coords[8] = {
    GLM_CSCOORD_LBN, GLM_CSCOORD_LTN, GLM_CSCOORD_RTN, GLM_CSCOORD_RBN,
    GLM_CSCOORD_LBF, GLM_CSCOORD_LTF, GLM_CSCOORD_RTF, GLM_CSCOORD_RBF
  };

  glm_frustum_corners_from_clip(invMat, coords, dest);
#elif CGLM_CONFIG_CLIP_CONTROL & CGLM_CLIP_CONTROL_ZO_BIT
  glm_frustum_corners_zo(invMat, dest);
#else
  glm_frustum_corners_no(invMat, dest);
#endif
}

/*!
 * @brief finds center of view frustum
 *
 * @param[in]  corners view frustum corners
 * @param[out] dest    view frustum center
 */
CGLM_INLINE
void
glm_frustum_center(CGLM_CONST vec4 corners[8], vec4 dest) {
  vec4 center;

  glm_vec4_copy(corners[0], center);

  glm_vec4_add(corners[1], center, center);
  glm_vec4_add(corners[2], center, center);
  glm_vec4_add(corners[3], center, center);
  glm_vec4_add(corners[4], center, center);
  glm_vec4_add(corners[5], center, center);
  glm_vec4_add(corners[6], center, center);
  glm_vec4_add(corners[7], center, center);

  glm_vec4_scale(center, 0.125f, dest);
}

/*!
 * @brief finds bounding box of frustum relative to given matrix e.g. view mat
 *
 * @param[in]  corners view frustum corners
 * @param[in]  m       matrix to convert existing conners
 * @param[out] box     bounding box as array [min, max]
 */
CGLM_INLINE
void
glm_frustum_box(CGLM_CONST vec4 corners[8], CGLM_CONST mat4 m, vec3 box[2]) {
  vec4 min, max, v;
  int  i;

  glm_mat4_mulv(m, corners[0], min);
  glm_vec4_copy(min, max);

  for (i = 1; i < 8; i++) {
    glm_mat4_mulv(m, corners[i], v);
    glm_vec4_minv(min, v, min);
    glm_vec4_maxv(max, v, max);
  }

  glm_vec3(min, box[0]);
  glm_vec3(max, box[1]);
}

/*!
 * @brief interpolates the four edges at splitDist / farDist
 *
 * @param[in]  corners       view frustum corners
 * @param[in]  splitDist     distance from the near plane to the split
 * @param[in]  farDist       distance between the near and far planes
 * @param[out] planeCorners  plane corners [LB, LT, RT, RB]
 */
CGLM_INLINE
void
glm_frustum_corners_at(CGLM_CONST vec4 corners[8],
                       float splitDist,
                       float farDist,
                       vec4  planeCorners[4]) {
  float t;

  t = splitDist / farDist;
  glm_vec4_lerp(corners[GLM_LBN], corners[GLM_LBF], t, planeCorners[0]);
  glm_vec4_lerp(corners[GLM_LTN], corners[GLM_LTF], t, planeCorners[1]);
  glm_vec4_lerp(corners[GLM_RTN], corners[GLM_RTF], t, planeCorners[2]);
  glm_vec4_lerp(corners[GLM_RBN], corners[GLM_RBF], t, planeCorners[3]);
}

#endif /* cglm_frustum_h */

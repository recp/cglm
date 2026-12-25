/*
 * Copyright (c), Recep Aslantas.
 *
 * MIT License (MIT), http://opensource.org/licenses/MIT
 * Full license can be found in the LICENSE file
 */

#ifndef cglm_simd_wasm_h
#define cglm_simd_wasm_h
#include "intrin.h"
#ifdef CGLM_SIMD_WASM
#include <wasm_simd128.h>

#define glmm_load(p)      wasm_v128_load(p)
#define glmm_store(p, a)  wasm_v128_store(p, (a))

#define glmm_set1(x)      wasm_f32x4_splat(x)
#define glmm_set1_ptr(x)  wasm_v128_load32_splat(x)
#define glmm_set1_rval(x) wasm_f32x4_splat(x)
#define glmm_128          v128_t

/* Match _MM_SHUFFLE: Wasm lists the selectors from lane 0 to lane 3. */
#define glmm_shuff1(xmm, z, y, x, w) wasm_i32x4_shuffle(xmm, xmm, w, x, y, z)

#define glmm_splat(x, lane) glmm_shuff1(x, lane, lane, lane, lane)

#define glmm_splat_x(x) glmm_splat(x, 0)
#define glmm_splat_y(x) glmm_splat(x, 1)
#define glmm_splat_z(x) glmm_splat(x, 2)
#define glmm_splat_w(x) glmm_splat(x, 3)

#define GLMM_NEGZEROf INT32_MIN /* sign bit of -0.0f */

/* Lane order is X, Y, Z, W (low to high). */
#define GLMM__SIGNMASKf(X, Y, Z, W) wasm_i32x4_const(X, Y, Z, W)

#define glmm_float32x4_SIGNMASK_PNPN GLMM__SIGNMASKf(0, GLMM_NEGZEROf, 0, GLMM_NEGZEROf)
#define glmm_float32x4_SIGNMASK_NPNP GLMM__SIGNMASKf(GLMM_NEGZEROf, 0, GLMM_NEGZEROf, 0)
#define glmm_float32x4_SIGNMASK_NPPN GLMM__SIGNMASKf(GLMM_NEGZEROf, 0, 0, GLMM_NEGZEROf)
#define glmm_float32x4_SIGNMASK_NEG  wasm_i32x4_const_splat(GLMM_NEGZEROf)

static inline glmm_128 glmm_abs(glmm_128 x)             { return wasm_f32x4_abs(x);     }
/* pmin/pmax keep their first operand on ties and unordered comparisons. */
static inline glmm_128 glmm_min(glmm_128 a, glmm_128 b) { return wasm_f32x4_pmin(b, a); }
static inline glmm_128 glmm_max(glmm_128 a, glmm_128 b) { return wasm_f32x4_pmax(b, a); }

static inline
glmm_128
glmm_vhadd(glmm_128 v) {
  glmm_128 x0;
  x0 = wasm_f32x4_add(v,  glmm_shuff1(v, 0, 1, 2, 3));
  x0 = wasm_f32x4_add(x0, glmm_shuff1(x0, 1, 0, 0, 1));
  return x0;
}

static inline
glmm_128
glmm_vhadds(glmm_128 v) {
  glmm_128 sums;
  /* [x+y, y+x, z+w, w+z]; only lane 0 gets the final sum. */
  sums = wasm_f32x4_add(v, glmm_shuff1(v, 2, 3, 0, 1));
  return wasm_f32x4_replace_lane(sums, 0, wasm_f32x4_extract_lane(sums, 0)
                                        + wasm_f32x4_extract_lane(sums, 2));
}

static inline
float
glmm_hadd(glmm_128 v) {
  return wasm_f32x4_extract_lane(glmm_vhadds(v), 0);
}

static inline
glmm_128
glmm_vhmin(glmm_128 v) {
  glmm_128 hi, pairs, y;
  hi    = glmm_shuff1(v, 3, 2, 3, 2); /* [2, 3, 2, 3] */
  pairs = glmm_min(hi, v);            /* [0|2, 1|3, 2|2, 3|3] */
  y     = glmm_splat_y(pairs);        /* [1|3, 1|3, 1|3, 1|3] */
  /* _mm_min_ss: keep the upper three lanes of pairs. */
  y = glmm_min(pairs, y);
  return wasm_f32x4_replace_lane(pairs, 0, wasm_f32x4_extract_lane(y, 0));
}

static inline
float
glmm_hmin(glmm_128 v) {
  return wasm_f32x4_extract_lane(glmm_vhmin(v), 0);
}

static inline
glmm_128
glmm_vhmax(glmm_128 v) {
  glmm_128 hi, pairs, y;
  hi    = glmm_shuff1(v, 3, 2, 3, 2); /* [2, 3, 2, 3] */
  pairs = glmm_max(hi, v);            /* [0|2, 1|3, 2|2, 3|3] */
  y     = glmm_splat_y(pairs);        /* [1|3, 1|3, 1|3, 1|3] */
  /* _mm_max_ss: keep the upper three lanes of pairs. */
  y = glmm_max(pairs, y);
  return wasm_f32x4_replace_lane(pairs, 0, wasm_f32x4_extract_lane(y, 0));
}

static inline
float
glmm_hmax(glmm_128 v) {
  return wasm_f32x4_extract_lane(glmm_vhmax(v), 0);
}

static inline
glmm_128
glmm_vdots(glmm_128 a, glmm_128 b) {
  return glmm_vhadds(wasm_f32x4_mul(a, b));
}

static inline
glmm_128
glmm_vdot(glmm_128 a, glmm_128 b) {
  glmm_128 x0;
  x0 = wasm_f32x4_mul(a, b);
  x0 = wasm_f32x4_add(x0, glmm_shuff1(x0, 1, 0, 3, 2));
  return wasm_f32x4_add(x0, glmm_shuff1(x0, 0, 1, 0, 1));
}

static inline
float
glmm_dot(glmm_128 a, glmm_128 b) {
  return glmm_hadd(wasm_f32x4_mul(a, b));
}

static inline
float
glmm_norm(glmm_128 a) {
  glmm_128 x0;
  /* [x*x+y*y, y*y+x*x, z*z+w*w, w*w+z*z]. */
  x0 = wasm_f32x4_mul(a, a);
  x0 = wasm_f32x4_add(x0, glmm_shuff1(x0, 2, 3, 0, 1));
  x0 = wasm_f32x4_add(x0, glmm_shuff1(x0, 1, 0, 3, 2));
  /* Keep the square root in SIMD even when sqrtf must set errno. */
  return wasm_f32x4_extract_lane(wasm_f32x4_sqrt(x0), 0);
}

static inline
float
glmm_norm2(glmm_128 a) {
  return glmm_dot(a, a);
}

static inline
float
glmm_norm_one(glmm_128 a) {
  return glmm_hadd(glmm_abs(a));
}

static inline
float
glmm_norm_inf(glmm_128 a) {
  return glmm_hmax(glmm_abs(a));
}

static inline
glmm_128
glmm_load3(const float v[3]) {
  return wasm_v128_load32_lane(&v[2], wasm_v128_load64_zero(v), 2);
}

static inline
void
glmm_store3(float v[3], glmm_128 vx) {
  wasm_v128_store64_lane(v, vx, 0);
  wasm_v128_store32_lane(&v[2], vx, 2);
}

static inline
glmm_128
glmm_div(glmm_128 a, glmm_128 b) {
  return wasm_f32x4_div(a, b);
}

static inline
glmm_128
glmm_fmadd(glmm_128 a, glmm_128 b, glmm_128 c) {
  return wasm_f32x4_add(c, wasm_f32x4_mul(a, b));
}

static inline
glmm_128
glmm_fnmadd(glmm_128 a, glmm_128 b, glmm_128 c) {
  return wasm_f32x4_sub(c, wasm_f32x4_mul(a, b));
}

static inline
glmm_128
glmm_fmsub(glmm_128 a, glmm_128 b, glmm_128 c) {
  return wasm_f32x4_sub(wasm_f32x4_mul(a, b), c);
}

static inline
glmm_128
glmm_fnmsub(glmm_128 a, glmm_128 b, glmm_128 c) {
  return wasm_f32x4_neg(wasm_f32x4_add(wasm_f32x4_mul(a, b), c));
}

/* Weight the left matrix columns by one column of the right matrix. */
static inline
glmm_128
glmm_mul3_col_wasm(glmm_128 l0, glmm_128 l1, glmm_128 l2, glmm_128 v) {
  glmm_128 r;
  r = wasm_f32x4_mul(l0, glmm_splat_x(v));
  r = glmm_fmadd(l1, glmm_splat_y(v), r);
  return glmm_fmadd(l2, glmm_splat_z(v), r);
}

static inline
glmm_128
glmm_mul4_col_wasm(glmm_128 l0, glmm_128 l1, glmm_128 l2, glmm_128 l3,
                   glmm_128 v) {
  return glmm_fmadd(l3, glmm_splat_w(v), glmm_mul3_col_wasm(l0, l1, l2, v));
}

static inline
void
glmm_transpose4_wasm(glmm_128 *r0, glmm_128 *r1, glmm_128 *r2, glmm_128 *r3) {
  glmm_128 t0, t1, t2, t3;

  /* _MM_TRANSPOSE4_PS: interleave pairs, then join their low/high halves. */
  t0 = wasm_i32x4_shuffle(*r0, *r1, 0, 4, 1, 5);
  t1 = wasm_i32x4_shuffle(*r0, *r1, 2, 6, 3, 7);
  t2 = wasm_i32x4_shuffle(*r2, *r3, 0, 4, 1, 5);
  t3 = wasm_i32x4_shuffle(*r2, *r3, 2, 6, 3, 7);

  *r0 = wasm_i32x4_shuffle(t0, t2, 0, 1, 4, 5);
  *r1 = wasm_i32x4_shuffle(t0, t2, 2, 3, 6, 7);
  *r2 = wasm_i32x4_shuffle(t1, t3, 0, 1, 4, 5);
  *r3 = wasm_i32x4_shuffle(t1, t3, 2, 3, 6, 7);
}

#endif
#endif /* cglm_simd_wasm_h */

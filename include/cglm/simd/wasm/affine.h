/*
 * Copyright (c), Recep Aslantas.
 *
 * MIT License (MIT), http://opensource.org/licenses/MIT
 * Full license can be found in the LICENSE file
 */

#ifndef cglm_affine_mat_wasm_h
#define cglm_affine_mat_wasm_h
#if defined(__wasm__) && defined(__wasm_simd128__)

#include "../../common.h"
#include "../intrin.h"

CGLM_INLINE
void
glm_mul_wasm(CGLM_CONST mat4 m1, CGLM_CONST mat4 m2, mat4 dest) {
  glmm_128 l0, l1, l2, l3, r0, r1, r2, r3;

  /* Column-major: only the translation column of m2 uses l3. */
  l0 = glmm_load(m1[0]);
  l1 = glmm_load(m1[1]);
  l2 = glmm_load(m1[2]);
  l3 = glmm_load(m1[3]);

  r0 = glmm_load(m2[0]);
  r1 = glmm_load(m2[1]);
  r2 = glmm_load(m2[2]);
  r3 = glmm_load(m2[3]);

  glmm_store(dest[0], glmm_mul3_col_wasm(l0, l1, l2, r0));
  glmm_store(dest[1], glmm_mul3_col_wasm(l0, l1, l2, r1));
  glmm_store(dest[2], glmm_mul3_col_wasm(l0, l1, l2, r2));
  glmm_store(dest[3], glmm_mul4_col_wasm(l0, l1, l2, l3, r3));
}

CGLM_INLINE
void
glm_mul_rot_wasm(CGLM_CONST mat4 m1, CGLM_CONST mat4 m2, mat4 dest) {
  glmm_128 l0, l1, l2, r0, r1, r2;

  /* A rotation on the right preserves the translation column of m1. */
  l0 = glmm_load(m1[0]);
  l1 = glmm_load(m1[1]);
  l2 = glmm_load(m1[2]);

  r0 = glmm_load(m2[0]);
  r1 = glmm_load(m2[1]);
  r2 = glmm_load(m2[2]);

  glmm_store(dest[0], glmm_mul3_col_wasm(l0, l1, l2, r0));
  glmm_store(dest[1], glmm_mul3_col_wasm(l0, l1, l2, r1));
  glmm_store(dest[2], glmm_mul3_col_wasm(l0, l1, l2, r2));
  glmm_store(dest[3], glmm_load(m1[3]));
}

CGLM_INLINE
void
glm_inv_tr_wasm(mat4 mat) {
  glmm_128 r0, r1, r2, r3, t, v;

  r0 = glmm_load(mat[0]);
  r1 = glmm_load(mat[1]);
  r2 = glmm_load(mat[2]);
  r3 = wasm_f32x4_const(0.0f, 0.0f, 0.0f, 1.0f);

  v = glmm_load(mat[3]);
  glmm_transpose4_wasm(&r0, &r1, &r2, &r3);
  /* Inverse translation = -R^T * v; r3 supplies the homogeneous lane. */
  t = wasm_f32x4_mul(r2, glmm_splat_z(v));
  t = glmm_fmadd(r1, glmm_splat_y(v), t);
  t = glmm_fmadd(r0, glmm_splat_x(v), t);

  glmm_store(mat[0], r0);
  glmm_store(mat[1], r1);
  glmm_store(mat[2], r2);
  glmm_store(mat[3], wasm_f32x4_sub(r3, t));
}

#endif
#endif /* cglm_affine_mat_wasm_h */

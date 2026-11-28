/*
 * Copyright (c), Recep Aslantas.
 *
 * MIT License (MIT), http://opensource.org/licenses/MIT
 * Full license can be found in the LICENSE file
 */

#ifndef cglm_mat3_wasm_h
#define cglm_mat3_wasm_h
#if defined(__wasm__) && defined(__wasm_simd128__)

#include "../../common.h"
#include "../intrin.h"

CGLM_INLINE
void
glm_mat3_mul_wasm(CGLM_CONST mat3 m1, CGLM_CONST mat3 m2, mat3 dest) {
  glmm_128 l0, l1, l2, r0, r1, r2, v0, v1, v2;

  /* Load nine floats as 4 + 4 + 1. Lane maps below are low to high. */
  l0 = glmm_load(m1[0]);                       /* [a00, a01, a02, a10] */
  l2 = glmm_load(&m1[1][1]);                   /* [a11, a12, a20, a21] */
  l1 = wasm_i32x4_shuffle(l0, l2, 3, 4, 5, 6); /* [a10, a11, a12, a20] */
  /* l2 = [a20, a21, a22, a22]; the fourth product lane is unused. */
  l2 = wasm_i32x4_shuffle(l2, glmm_set1_ptr(&m1[2][2]), 2, 3, 4, 4);

  r0 = glmm_load(m2[0]);        /* [b00, b01, b02, b10] */
  r1 = glmm_load(&m2[1][1]);    /* [b11, b12, b20, b21] */
  r2 = glmm_set1_ptr(&m2[2][2]); /* [b22, b22, b22, b22] */

  v0 = glmm_mul3_col_wasm(l0, l1, l2, r0);

  v1 = wasm_f32x4_mul(l0, glmm_splat_w(r0));
  v1 = glmm_fmadd(l1, glmm_splat_x(r1), v1);
  v1 = glmm_fmadd(l2, glmm_splat_y(r1), v1);

  /* v2[2] = a02 * b20 + a12 * b21 + a22 * b22. */
  v2 = wasm_f32x4_mul(l0, glmm_splat_z(r1));
  v2 = glmm_fmadd(l1, glmm_splat_w(r1), v2);
  v2 = glmm_fmadd(l2, r2, v2);

  /* Pack nine results back into the same 4 + 4 + 1 layout. */
  glmm_store(dest[0], wasm_i32x4_shuffle(v0, v1, 0, 1, 2, 4));
  glmm_store(&dest[1][1], wasm_i32x4_shuffle(v1, v2, 1, 2, 4, 5));
  /* Preserve the +0 from the original dot product's padded fourth lane. */
  wasm_v128_store32_lane(&dest[2][2],
                        wasm_f32x4_add(v2, wasm_f32x4_splat(0.0f)), 2);
}

#endif
#endif /* cglm_mat3_wasm_h */

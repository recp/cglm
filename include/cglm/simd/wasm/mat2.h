/*
 * Copyright (c), Recep Aslantas.
 *
 * MIT License (MIT), http://opensource.org/licenses/MIT
 * Full license can be found in the LICENSE file
 */

#ifndef cglm_mat2_wasm_h
#define cglm_mat2_wasm_h
#if defined(__wasm__) && defined(__wasm_simd128__)

#include "../../common.h"
#include "../intrin.h"

CGLM_INLINE
void
glm_mat2_mul_wasm(CGLM_CONST mat2 m1, CGLM_CONST mat2 m2, mat2 dest) {
  glmm_128 l0, l1, r, v;

  l0 = wasm_v128_load64_splat(m1[0]);
  l1 = wasm_v128_load64_splat(m1[1]);
  r  = glmm_load(m2[0]);

  /* [a b a b] * [e e g g] + [c d c d] * [f f h h]:
     dest[0][0] = a * e + c * f;
     dest[0][1] = b * e + d * f;
     dest[1][0] = a * g + c * h;
     dest[1][1] = b * g + d * h; */
  v = wasm_f32x4_mul(l1, glmm_shuff1(r, 3, 3, 1, 1));
  v = glmm_fmadd(l0, glmm_shuff1(r, 2, 2, 0, 0), v);
  glmm_store(dest[0], v);
}

CGLM_INLINE
void
glm_mat2_transp_wasm(CGLM_CONST mat2 m, mat2 dest) {
  /* d c b a */
  /* d b c a */
  glmm_store(dest[0], glmm_shuff1(glmm_load(m[0]), 3, 1, 2, 0));
}

#endif
#endif /* cglm_mat2_wasm_h */

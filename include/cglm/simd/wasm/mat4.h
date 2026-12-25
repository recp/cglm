/*
 * Copyright (c), Recep Aslantas.
 *
 * MIT License (MIT), http://opensource.org/licenses/MIT
 * Full license can be found in the LICENSE file
 */

#ifndef cglm_mat_wasm_h
#define cglm_mat_wasm_h
#if defined(__wasm__) && defined(__wasm_simd128__)

#include "../../common.h"
#include "../intrin.h"

#define glm_mat4_inv_precise_wasm(mat, dest) glm_mat4_inv_wasm(mat, dest)

CGLM_INLINE
void
glm_mat4_scale_wasm(mat4 m, float s) {
  glmm_128 x0;
  x0 = wasm_f32x4_splat(s);

  glmm_store(m[0], wasm_f32x4_mul(glmm_load(m[0]), x0));
  glmm_store(m[1], wasm_f32x4_mul(glmm_load(m[1]), x0));
  glmm_store(m[2], wasm_f32x4_mul(glmm_load(m[2]), x0));
  glmm_store(m[3], wasm_f32x4_mul(glmm_load(m[3]), x0));
}

CGLM_INLINE
void
glm_mat4_transp_wasm(CGLM_CONST mat4 m, mat4 dest) {
  glmm_128 r0, r1, r2, r3;

  r0 = glmm_load(m[0]);
  r1 = glmm_load(m[1]);
  r2 = glmm_load(m[2]);
  r3 = glmm_load(m[3]);

  glmm_transpose4_wasm(&r0, &r1, &r2, &r3);

  glmm_store(dest[0], r0);
  glmm_store(dest[1], r1);
  glmm_store(dest[2], r2);
  glmm_store(dest[3], r3);
}

CGLM_INLINE
void
glm_mat4_mul_wasm(CGLM_CONST mat4 m1, CGLM_CONST mat4 m2, mat4 dest) {
  glmm_128 l0, l1, l2, l3, r0, r1, r2, r3;

  /* Column-major: dest[j] = m1 * m2[j]. Either matrix may be dest. */
  l0 = glmm_load(m1[0]);
  l1 = glmm_load(m1[1]);
  l2 = glmm_load(m1[2]);
  l3 = glmm_load(m1[3]);

  r0 = glmm_load(m2[0]);
  r1 = glmm_load(m2[1]);
  r2 = glmm_load(m2[2]);
  r3 = glmm_load(m2[3]);

  glmm_store(dest[0], glmm_mul4_col_wasm(l0, l1, l2, l3, r0));
  glmm_store(dest[1], glmm_mul4_col_wasm(l0, l1, l2, l3, r1));
  glmm_store(dest[2], glmm_mul4_col_wasm(l0, l1, l2, l3, r2));
  glmm_store(dest[3], glmm_mul4_col_wasm(l0, l1, l2, l3, r3));
}

CGLM_INLINE
void
glm_mat4_mulv_wasm(CGLM_CONST mat4 m, const vec4 v, vec4 dest) {
  glmm_128 r, v0;

  v0 = glmm_load(v);

  r = wasm_f32x4_mul(glmm_load(m[3]), glmm_splat_w(v0));
  r = glmm_fmadd(glmm_load(m[2]), glmm_splat_z(v0), r);
  r = glmm_fmadd(glmm_load(m[1]), glmm_splat_y(v0), r);
  r = glmm_fmadd(glmm_load(m[0]), glmm_splat_x(v0), r);
  glmm_store(dest, r);
}

CGLM_INLINE
float
glm_mat4_det_wasm(CGLM_CONST mat4 mat) {
  glmm_128 r0, r1, r2, r3, x0, x1, x2;

  /* 127 <- 0, [square] det(A) = det(At) */
  r0 = glmm_load(mat[0]); /* d c b a */
  r1 = glmm_load(mat[1]); /* h g f e */
  r2 = glmm_load(mat[2]); /* l k j i */
  r3 = glmm_load(mat[3]); /* p o n m */

  /*
   t[1] = j * p - n * l;
   t[2] = j * o - n * k;
   t[3] = i * p - m * l;
   t[4] = i * o - m * k;
   */
  x0 = glmm_fnmadd(glmm_shuff1(r3, 0, 0, 1, 1), glmm_shuff1(r2, 2, 3, 2, 3),
                   wasm_f32x4_mul(glmm_shuff1(r2, 0, 0, 1, 1),
                                  glmm_shuff1(r3, 2, 3, 2, 3)));
  /*
   t[0] = k * p - o * l;
   t[0] = k * p - o * l;
   t[5] = i * n - m * j;
   t[5] = i * n - m * j;
   */
  x1 = glmm_fnmadd(glmm_shuff1(r3, 0, 0, 2, 2), glmm_shuff1(r2, 1, 1, 3, 3),
                   wasm_f32x4_mul(glmm_shuff1(r2, 0, 0, 2, 2),
                                  glmm_shuff1(r3, 1, 1, 3, 3)));

  /*
     a * (f * t[0] - g * t[1] + h * t[2])
   - b * (e * t[0] - g * t[3] + h * t[4])
   + c * (e * t[1] - f * t[3] + h * t[5])
   - d * (e * t[2] - f * t[4] + g * t[5])
   */
  x2 = glmm_fnmadd(glmm_shuff1(r1, 1, 1, 2, 2), glmm_shuff1(x0, 3, 2, 2, 0),
                   wasm_f32x4_mul(glmm_shuff1(r1, 0, 0, 0, 1),
                                  wasm_i32x4_shuffle(x1, x0, 0, 0, 4, 5)));
  x2 = glmm_fmadd(glmm_shuff1(r1, 2, 3, 3, 3),
                  wasm_i32x4_shuffle(x0, x1, 1, 3, 6, 6),
                  x2);
  x2 = wasm_f32x4_mul(x2, r0);
  /* (a*c0 - b*c1) + (c*c2 - d*c3), without a separate sign mask. */
  x2 = wasm_f32x4_sub(x2, glmm_shuff1(x2, 2, 3, 0, 1));
  return wasm_f32x4_extract_lane(x2, 0) + wasm_f32x4_extract_lane(x2, 2);
}

CGLM_INLINE
void
glm_mat4_inv_wasm(CGLM_CONST mat4 mat, mat4 dest) {
  glmm_128 r0, r1, r2, r3,
         v0, v1, v2, v3,
         t0, t1, t2, t3, t4, t5,
         x0, x1, x2, x3, x4, x5, x6, x7;

  /* 127 <- 0 */
  r0 = glmm_load(mat[0]); /* d c b a */
  r1 = glmm_load(mat[1]); /* h g f e */
  r2 = glmm_load(mat[2]); /* l k j i */
  r3 = glmm_load(mat[3]); /* p o n m */

  x0 = wasm_i32x4_shuffle(r3, r2, 6, 7, 2, 3);           /* p o l k */
  x3 = wasm_i32x4_shuffle(r2, r3, 0, 1, 4, 5);           /* n m j i */
  x1 = glmm_shuff1(x0, 1, 3, 3, 3);                      /* l p p p */
  x2 = glmm_shuff1(x0, 0, 2, 2, 2);                      /* k o o o */
  x4 = glmm_shuff1(x3, 1, 3, 3, 3);                      /* j n n n */
  x7 = glmm_shuff1(x3, 0, 2, 2, 2);                      /* i m m m */

  x6 = wasm_i32x4_shuffle(r2, r1, 0, 0, 4, 4);           /* e e i i */
  x5 = wasm_i32x4_shuffle(r2, r1, 1, 1, 5, 5);           /* f f j j */
  x3 = wasm_i32x4_shuffle(r2, r1, 2, 2, 6, 6);           /* g g k k */
  x0 = wasm_i32x4_shuffle(r2, r1, 3, 3, 7, 7);           /* h h l l */

  /* Packed 2x2 minors, from lane 0 to lane 3:
         lanes 0 and 1   lane 2          lane 3
     t0  k*p - o*l       g*p - o*h       g*l - k*h
     t1  j*p - n*l       f*p - n*h       f*l - j*h
     t2  j*o - n*k       f*o - n*g       f*k - j*g
     t3  i*p - m*l       e*p - m*h       e*l - i*h
     t4  i*o - m*k       e*o - m*g       e*k - i*g
     t5  i*n - m*j       e*n - m*f       e*j - i*f */
  t0 = glmm_fnmadd(x2, x0, wasm_f32x4_mul(x3, x1));
  t1 = glmm_fnmadd(x4, x0, wasm_f32x4_mul(x5, x1));
  t2 = glmm_fnmadd(x4, x3, wasm_f32x4_mul(x5, x2));
  t3 = glmm_fnmadd(x7, x0, wasm_f32x4_mul(x6, x1));
  t4 = glmm_fnmadd(x7, x3, wasm_f32x4_mul(x6, x2));
  t5 = glmm_fnmadd(x7, x5, wasm_f32x4_mul(x6, x4));

  x4 = wasm_i32x4_shuffle(r0, r1, 0, 1, 4, 5);           /* f e b a */
  x5 = wasm_i32x4_shuffle(r1, r0, 6, 7, 2, 3);           /* h g d c */

  x0 = glmm_shuff1(x4, 0, 0, 0, 2);                      /* a a a e */
  x1 = glmm_shuff1(x4, 1, 1, 1, 3);                      /* b b b f */
  x2 = glmm_shuff1(x5, 0, 0, 0, 2);                      /* c c c g */
  x3 = glmm_shuff1(x5, 1, 1, 1, 3);                      /* d d d h */

  /* Cofactor columns, before applying signs (lane 0 first):
     v0 = [f b b b] * t0 - [g c c c] * t1 + [h d d d] * t2
     v1 = [e a a a] * t0 - [g c c c] * t3 + [h d d d] * t4
     v2 = [e a a a] * t1 - [f b b b] * t3 + [h d d d] * t5
     v3 = [e a a a] * t2 - [f b b b] * t4 + [g c c c] * t5 */
  v2 = wasm_f32x4_mul(x0, t1);
  v1 = wasm_f32x4_mul(x0, t0);
  v3 = wasm_f32x4_mul(x0, t2);
  v0 = wasm_f32x4_mul(x1, t0);

  v2 = glmm_fnmadd(x1, t3, v2);
  v3 = glmm_fnmadd(x1, t4, v3);
  v0 = glmm_fnmadd(x2, t1, v0);
  v1 = glmm_fnmadd(x2, t3, v1);

  v3 = glmm_fmadd(x2, t5, v3);
  v0 = glmm_fmadd(x3, t2, v0);
  v2 = glmm_fmadd(x3, t5, v2);
  v1 = glmm_fmadd(x3, t4, v1);

  /* Expand the determinant along the first column of mat. */
  x0 = wasm_i32x4_shuffle(v0, v1, 0, 0, 4, 4);
  x1 = wasm_i32x4_shuffle(v2, v3, 0, 0, 4, 4);
  x0 = wasm_i32x4_shuffle(x0, x1, 0, 2, 4, 6);
  x0 = wasm_f32x4_mul(x0, r0);
  /* (a*c0 - d*c3) + (c*c2 - b*c1), broadcast to all four lanes. */
  x1 = glmm_shuff1(x0, 2, 0, 2, 0); /* [a*c0, c*c2, a*c0, c*c2] */
  x0 = wasm_f32x4_sub(x1, glmm_shuff1(x0, 1, 3, 1, 3));
  x0 = wasm_f32x4_add(x0, glmm_shuff1(x0, 2, 3, 0, 1));

  /* Fold the cofactor signs into 1/det: [+ - + -] for v0/v2,
     [- + - +] for v1/v3. */
  x1 = wasm_f32x4_div(wasm_f32x4_const(1.0f, -1.0f, 1.0f, -1.0f), x0);
  /* Swap adjacent lanes: [+ - + -] -> [- + - +]. */
  x2 = glmm_shuff1(x1, 2, 3, 0, 1);
  glmm_store(dest[0], wasm_f32x4_mul(v0, x1));
  glmm_store(dest[1], wasm_f32x4_mul(v1, x2));
  glmm_store(dest[2], wasm_f32x4_mul(v2, x1));
  glmm_store(dest[3], wasm_f32x4_mul(v3, x2));
}

CGLM_INLINE
void
glm_mat4_inv_fast_wasm(CGLM_CONST mat4 mat, mat4 dest) {
  /* SIMD128 has no approximate reciprocal; both versions use full division. */
  glm_mat4_inv_wasm(mat, dest);
}

#endif
#endif /* cglm_mat_wasm_h */

/*
 * Copyright (c), Recep Aslantas.
 *
 * MIT License (MIT), http://opensource.org/licenses/MIT
 * Full license can be found in the LICENSE file
 */

#ifndef cglm_mat3_neon_h
#define cglm_mat3_neon_h
#if defined(CGLM_NEON_FP)

#include "../../common.h"
#include "../intrin.h"

CGLM_INLINE
void
glm_mat3_mul_neon(CGLM_CONST mat3 m1, CGLM_CONST mat3 m2, mat3 dest) {
  float32x4_t a0, a1, a2, b0, b1, b2, c0, c1, c2;

  /* Load columns safely within the 36-byte (9-float) bounds of mat3:
   * a0     = [a00, a01, a02, a10]  (bytes  0..15)
   * a1     = [a10, a11, a12, a20]  (bytes 12..27)
   * a2_raw = [a12, a20, a21, a22]  (bytes 20..35) -> ext(1) = [a20, a21, a22, a12]
   */
  a0 = vld1q_f32(&m1[0][0]);
  a1 = vld1q_f32(&m1[1][0]);
  a2 = vld1q_f32(&m1[1][2]);
  a2 = vextq_f32(a2, a2, 1);

  b0 = vld1q_f32(&m2[0][0]);
  b1 = vld1q_f32(&m2[1][0]);
  b2 = vld1q_f32(&m2[1][2]);

#if CGLM_ARM64
  c0 = vmulq_laneq_f32(a0, b0, 0);
  c1 = vmulq_laneq_f32(a0, b1, 0);
  c2 = vmulq_laneq_f32(a0, b2, 1);

  c0 = vfmaq_laneq_f32(c0, a1, b0, 1);
  c1 = vfmaq_laneq_f32(c1, a1, b1, 1);
  c2 = vfmaq_laneq_f32(c2, a1, b2, 2);

  c0 = vfmaq_laneq_f32(c0, a2, b0, 2);
  c1 = vfmaq_laneq_f32(c1, a2, b1, 2);
  c2 = vfmaq_laneq_f32(c2, a2, b2, 3);

  /* Pack 9 output floats without overlapping writes or out-of-bounds stores:
   * [d00, d01, d02, d10] -> bytes  0..15
   * [d11, d12, d20, d21] -> bytes 16..31
   * [d22]                -> bytes 32..35
   */
  vst1q_f32(&dest[0][0], vcopyq_laneq_f32(c0, 3, c1, 0));
  vst1q_f32(&dest[1][1],
            vcombine_f32(vext_f32(vget_low_f32(c1), vget_high_f32(c1), 1),
                         vget_low_f32(c2)));
  vst1q_lane_f32(&dest[2][2], c2, 2);
#else
  c0 = vmulq_f32(a0, glmm_splat_x(b0));
  c1 = vmulq_f32(a0, glmm_splat_x(b1));
  c2 = vmulq_f32(a0, glmm_splat_y(b2));

  c0 = glmm_fmadd(a1, glmm_splat_y(b0), c0);
  c1 = glmm_fmadd(a1, glmm_splat_y(b1), c1);
  c2 = glmm_fmadd(a1, glmm_splat_z(b2), c2);

  c0 = glmm_fmadd(a2, glmm_splat_z(b0), c0);
  c1 = glmm_fmadd(a2, glmm_splat_z(b1), c1);
  c2 = glmm_fmadd(a2, glmm_splat_w(b2), c2);

  vst1_f32(&dest[0][0], vget_low_f32(c0));
  vst1q_lane_f32(&dest[0][2], c0, 2);
  vst1_f32(&dest[1][0], vget_low_f32(c1));
  vst1q_lane_f32(&dest[1][2], c1, 2);
  vst1_f32(&dest[2][0], vget_low_f32(c2));
  vst1q_lane_f32(&dest[2][2], c2, 2);
#endif
}

#endif
#endif /* cglm_mat3_neon_h */

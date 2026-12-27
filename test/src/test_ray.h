/*
 * Copyright (c), Recep Aslantas.
 *
 * MIT License (MIT), http://opensource.org/licenses/MIT
 * Full license can be found in the LICENSE file
 */

#include "test_common.h"

TEST_IMPL(GLM_PREFIX, ray_triangle) {
  /* Check whether a simple hit is recognized with the right distance */
  vec3  origin    = { 0.0f,  0.0f,  0.0f};
  vec3  direction = { 1.0f,  0.0f,  0.0f};
  vec3  opposite  = {-1.0f,  0.0f,  0.0f};
  vec3  v0        = { 5.0f, -1.0f,  1.0f};
  vec3  v1        = { 5.0f, -1.0f, -1.0f};
  vec3  v2        = { 5.0f,  1.0f,  0.0f};
  float d;
  bool  hit;

  hit = GLM(ray_triangle)(origin, direction, v0, v1, v2, &d);
  ASSERT(hit);
  ASSERT(fabsf(d - 5.0f) <= 0.0000009f);

  /* Check whether a simple miss works */
  hit = GLM(ray_triangle)(origin, opposite, v0, v1, v2, &d);
  ASSERT(!hit);

  /* Check that we can disregard distance and pass NULL pointer instead */
  hit = GLM(ray_triangle)(origin, direction, v0, v1, v2, NULL);
  ASSERT(hit);

  TEST_SUCCESS
}

TEST_IMPL(GLM_PREFIX, ray_sphere) {
  vec4  sphere = {5.0f, 0.0f, 0.0f, 1.0f}; /* Sphere: center at (5, 0, 0) with radius 1 */
  float t1, t2;
  bool  hit;

  /* Case 1: Ray misses the sphere */
  hit = GLM(ray_sphere)((vec3){10.0f, 3.0f, 0.0f}, (vec3){1.0f, 0.0f, 0.0f}, sphere, &t1, &t2);
  ASSERT(!hit); /* Expect no intersection */

  /* Case 2: Ray starts inside the sphere */
  hit = GLM(ray_sphere)((vec3){5.0f, 0.5f, 0.0f}, (vec3){1.0f, 0.0f, 0.0f}, sphere, &t1, &t2);
  ASSERT(hit); /* Expect an intersection */
  ASSERT(t1 < 0 && t2 > 0); /* Ray exits at t2 */

  /* Case 3: Ray intersects the sphere from outside */
  hit = GLM(ray_sphere)((vec3){0.0f, 0.0f, 0.0f}, (vec3){1.0f, 0.0f, 0.0f}, sphere, &t1, &t2);
  ASSERT(hit); /* Expect an intersection */
  ASSERT(t1 > 0 && t2 > 0); /* Intersections at t1 and t2 */

  TEST_SUCCESS
}

TEST_IMPL(GLM_PREFIX, ray_aabb) {
  vec3  box[2] = {{-1.0f, -1.0f, -1.0f}, {1.0f, 1.0f, 1.0f}};
  vec3  origin = {-3.0f, 0.0f, 0.0f};
  vec3  dir    = { 2.0f, 0.0f, 0.0f};
  float t1, t2;

  /* Parameters are relative to the supplied direction. */
  ASSERT(GLM(ray_aabb)(origin, dir, box, &t1, &t2));
  ASSERT(t1 == 1.0f && t2 == 2.0f);

  /* A parallel ray can run along a face, but not outside it. */
  origin[1] = 1.0f;
  dir[1] = -0.0f;
  ASSERT(GLM(ray_aabb)(origin, dir, box, NULL, NULL));
  origin[1] = 2.0f;
  ASSERT(!GLM(ray_aabb)(origin, dir, box, &t1, &t2));
  ASSERT(t1 == 1.0f && t2 == 2.0f);

  /* Touching just one edge still counts as a hit. */
  origin[1] = 1.0f;
  dir[0] = 1.0f;
  dir[1] = -1.0f;
  ASSERT(GLM(ray_aabb)(origin, dir, box, &t1, &t2));
  ASSERT(t1 == 2.0f && t2 == 2.0f);
  dir[1] = -2.0f;
  ASSERT(!GLM(ray_aabb)(origin, dir, box, NULL, NULL));

  /* The origin is inside, on the surface, then past the box. */
  glm_vec3_zero(origin);
  glm_vec3_zero(dir);
  ASSERT(!GLM(ray_aabb)(origin, dir, box, NULL, NULL));
  dir[2] = -1.0f;
  ASSERT(GLM(ray_aabb)(origin, dir, box, &t1, &t2));
  ASSERT(t1 == -1.0f && t2 == 1.0f);
  origin[2] = -1.0f;
  ASSERT(GLM(ray_aabb)(origin, dir, box, NULL, &t2));
  ASSERT(t2 == 0.0f);
  origin[2] = -2.0f;
  ASSERT(!GLM(ray_aabb)(origin, dir, box, &t1, NULL));

  TEST_SUCCESS
}

TEST_IMPL(GLM_PREFIX, ray_at) {
  vec3 origin    = {0.0f, 0.0f, 0.0f};
  vec3 direction = {1.0f, 1.0f, 1.0f};  /* Diagonal direction */
  float distance = sqrtf(3.0f);         /* Distance along the ray; sqrt(3) for unit length due to direction normalization */
  vec3 result;

  /* Normalize the direction to ensure accurate distance measurement */
  glm_vec3_normalize(direction);

  GLM(ray_at)(origin, direction, distance, result);
  ASSERT(fabsf(result[0] - 1.0f) <= 0.0000009f);  /* Expecting to be 1 unit along the x-axis */
  ASSERT(fabsf(result[1] - 1.0f) <= 0.0000009f);  /* Expecting to be 1 unit along the y-axis */
  ASSERT(fabsf(result[2] - 1.0f) <= 0.0000009f);  /* Expecting to be 1 unit along the z-axis */

  TEST_SUCCESS
}

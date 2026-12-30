/*
 * Copyright (c), Recep Aslantas.
 *
 * MIT License (MIT), http://opensource.org/licenses/MIT
 * Full license can be found in the LICENSE file
 */

#include "test_common.h"

TEST_IMPL(ease_bounce_inout) {
  ASSERT(glm_eq(glm_ease_bounce_inout(0.0f), 0.0f))
  ASSERT(glm_eq(glm_ease_bounce_inout(0.25f),
                0.5f * glm_ease_bounce_in(0.5f)))
  ASSERT(glm_eq(glm_ease_bounce_inout(0.5f), 0.5f))
  ASSERT(glm_eq(glm_ease_bounce_inout(0.75f),
                0.5f * glm_ease_bounce_out(0.5f) + 0.5f))
  ASSERT(glm_eq(glm_ease_bounce_inout(1.0f), 1.0f))

  TEST_SUCCESS
}

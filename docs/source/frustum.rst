.. default-domain:: C

frustum
=============

Header: cglm/frustum.h

Frustum planes and corners use the same depth range as the projection.
The default is **NO** ([-1, 1]). Define ``CGLM_FORCE_DEPTH_ZERO_TO_ONE``
before including cglm for **ZO** ([0, 1]). Both ranges work with left-handed
and right-handed matrices.

For an infinite projection the far plane has zero coefficients. Corners
with zero homogeneous W remain directions at infinity. Use a finite
projection for ``glm_frustum_box``, ``glm_frustum_center`` and
``glm_frustum_corners_at``, which require finite positions.

Use the ``_no`` or ``_zo`` functions to select the range for a specific matrix.
The generic ``glmc_`` functions use the library's build configuration.

.. code-block:: c

   vec4 planes[6], corners[8];
   mat4 invViewProj;

   glm_frustum_planes_zo(viewProj, planes);
   glm_mat4_inv(viewProj, invViewProj);
   glm_frustum_corners_zo(invViewProj, corners);

To override the corners used by ``glm_frustum_corners``, define
``GLM_CUSTOM_CLIPSPACE`` and provide all eight initializers below.
The explicit variants and plane extraction keep their standard clip bounds.

Default NO coordinates:

.. code-block:: c

   /* near */
   #define GLM_CSCOORD_LBN {-1.0f, -1.0f, -1.0f, 1.0f}
   #define GLM_CSCOORD_LTN {-1.0f,  1.0f, -1.0f, 1.0f}
   #define GLM_CSCOORD_RTN { 1.0f,  1.0f, -1.0f, 1.0f}
   #define GLM_CSCOORD_RBN { 1.0f, -1.0f, -1.0f, 1.0f}

   /* far */
   #define GLM_CSCOORD_LBF {-1.0f, -1.0f,  1.0f, 1.0f}
   #define GLM_CSCOORD_LTF {-1.0f,  1.0f,  1.0f, 1.0f}
   #define GLM_CSCOORD_RTF { 1.0f,  1.0f,  1.0f, 1.0f}
   #define GLM_CSCOORD_RBF { 1.0f, -1.0f,  1.0f, 1.0f}


Explain of short names:
  * **LBN**: left  bottom near
  * **LTN**: left  top    near
  * **RTN**: right top    near
  * **RBN**: right bottom near
  * **LBF**: left  bottom far
  * **LTF**: left  top    far
  * **RTF**: right top    far
  * **RBF**: right bottom far

Table of contents (click to go):
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Macros:

.. code-block:: c

   GLM_LBN    0 /* left  bottom near */
   GLM_LTN    1 /* left  top    near */
   GLM_RTN    2 /* right top    near */
   GLM_RBN    3 /* right bottom near */

   GLM_LBF    4 /* left  bottom far  */
   GLM_LTF    5 /* left  top    far  */
   GLM_RTF    6 /* right top    far  */
   GLM_RBF    7 /* right bottom far  */

   GLM_LEFT   0
   GLM_RIGHT  1
   GLM_BOTTOM 2
   GLM_TOP    3
   GLM_NEAR   4
   GLM_FAR    5

Functions:

1. :c:func:`glm_frustum_planes`
#. :c:func:`glm_frustum_planes_no`
#. :c:func:`glm_frustum_planes_zo`
#. :c:func:`glm_frustum_corners`
#. :c:func:`glm_frustum_corners_no`
#. :c:func:`glm_frustum_corners_zo`
#. :c:func:`glm_frustum_center`
#. :c:func:`glm_frustum_box`
#. :c:func:`glm_frustum_corners_at`

Functions documentation
~~~~~~~~~~~~~~~~~~~~~~~

.. c:function:: void glm_frustum_planes_no(mat4 m, vec4 dest[6])

    Extracts planes for a [-1, 1] clip depth range.

.. c:function:: void glm_frustum_planes_zo(mat4 m, vec4 dest[6])

    Extracts planes for a [0, 1] clip depth range.

.. c:function:: void  glm_frustum_planes(mat4 m, vec4 dest[6])

    | extracts view frustum planes

    planes' space:
     - if m = proj:     View Space
     - if m = viewProj: World Space
     - if m = MVP:      Object Space

    You probably want to extract planes in world space so use viewProj as m
    Computing viewProj:

    .. code-block:: c

       glm_mat4_mul(proj, view, viewProj);

    Extracted plane order: [left, right, bottom, top, near, far]

    Parameters:
      | *[in]*  **m**     matrix
      | *[out]* **dest**  extracted view frustum planes

.. c:function:: void glm_frustum_corners_no(mat4 invMat, vec4 dest[8])

    Extracts corners for a [-1, 1] clip depth range.

.. c:function:: void glm_frustum_corners_zo(mat4 invMat, vec4 dest[8])

    Extracts corners for a [0, 1] clip depth range.

.. c:function:: void  glm_frustum_corners(mat4 invMat, vec4 dest[8])

    | extracts view frustum corners using clip-space coordinates

    corners' space:
     - if m = invViewProj: World Space
     - if m = invMVP:      Object Space

    You probably want to extract corners in world space so use **invViewProj**
    Computing invViewProj:

    .. code-block:: c

       glm_mat4_mul(proj, view, viewProj);
       ...
       glm_mat4_inv(viewProj, invViewProj);

    if you have a near coord at **i** index,
    you can get it's far coord by i + 4;
    follow example below to understand that

    For instance to find center coordinates between a near and its far coord:

    .. code-block:: c

       for (j = 0; j < 4; j++) {
         glm_vec3_center(corners[i], corners[i + 4], centerCorners[i]);
       }

    corners[i + 4] is far of corners[i] point.

    Parameters:
      | *[in]*  **invMat** matrix
      | *[out]* **dest**   extracted view frustum corners

.. c:function:: void  glm_frustum_center(vec4 corners[8], vec4 dest)

    | finds center of view frustum

    Parameters:
      | *[in]*  **corners**  view frustum corners
      | *[out]* **dest**     view frustum center

.. c:function:: void  glm_frustum_box(vec4 corners[8], mat4 m, vec3 box[2])

    | finds bounding box of frustum relative to given matrix e.g. view mat

    Parameters:
      | *[in]*  **corners**  view frustum corners
      | *[in]*  **m**        matrix to convert existing conners
      | *[out]* **box**      bounding box as array [min, max]

.. c:function:: void  glm_frustum_corners_at(vec4  corners[8], float splitDist, float farDist, vec4  planeCorners[4])

    Interpolates each near-to-far edge at ``splitDist / farDist``.
    To split at a view distance ``d`` measured from the camera, pass
    ``d - zNear`` and ``zFar - zNear`` for the two distances.

    Parameters:
      | *[in]*  **corners**       frustum corners
      | *[in]*  **splitDist**     distance from the near plane to the split
      | *[in]*  **farDist**       distance between the near and far planes
      | *[out]* **planeCorners**  four corners in LB, LT, RT, RB order

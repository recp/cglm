.. default-domain:: C

plane
================================================================================

Header: cglm/plane.h

See :doc:`frustum` for functions that extract planes from a view-projection matrix.

**Definition of plane:**

Plane equation:  **Ax + By + Cz + D = 0**

A **vec4** stores the coefficients **[A, B, C, D]**. The first three
components form the plane normal. For a unit normal, **D** is the signed
distance from the plane to the origin.

Table of contents (click to go):
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Functions:

1. :c:func:`glm_plane_normalize`


Functions documentation
~~~~~~~~~~~~~~~~~~~~~~~

.. doxygenfunction:: glm_plane_normalize

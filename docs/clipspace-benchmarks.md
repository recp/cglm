# Camera and frustum measurements

Apple M6, Apple Clang 21, arm64, `-O3`. Compare the inline functions
against `c46b86b` using the same preallocated arrays. Rotate the order of
the implementations. Each sample processes 16,384 items in batches of 1,
64 or 4,096. Discard 10 warmups per process and collect 200 samples in
each of three processes. Values below are ns per item for batches of 64.

| Function | Original p50 / p95 / p99 | Updated p50 / p95 / p99 |
| --- | --- | --- |
| `glm_look_rh` | 4.199 / 10.546 / 11.439 | 3.827 / 9.666 / 11.045 |
| `glm_frustum_box` | 10.351 / 14.058 / 17.939 | 4.011 / 5.997 / 6.299 |
| `glm_frustum_corners_zo` | 2.945 / 4.260 / 4.944 | 2.869 / 4.115 / 5.241 |

For the view comparison, use integer eye positions and directions in
multiples of 1/128 so the old addition preserves the direction. Test the
large-coordinate case separately. For bounds, use eight perspective corners
and an affine view matrix. At 4,096 inputs, the vec4 reduction took 4.23 ns
versus 10.81 ns. With two concurrent processes it took 4.30 versus 10.96 ns.
Two independent min/max chains gave 4.19 ns in the single-process test
and regressed slightly on Rosetta. Keep one chain. The combined view,
picking and bounds harness peaked at 3.33 MB per arm64 process.

For finite corner extraction, invert perspective-view matrices with
near 0.1 and far 100. Check all outputs byte for byte. Handling zero W
with separate scalar divides took 4.04 ns. Packing the four divisors
recovered that cost on arm64. On Rosetta x86-64 the packed version took
5.13 versus 4.48 ns. Reordering the matrix sums changed x86-64 results.
Preserve the order and investigate the zero-W check on native x86-64.

For `glm_pickmatrix`, writing four entries after initializing the output
to identity raised the median at 4,096 inputs from 0.90 to 1.35 ns.
Initializing a local matrix and copying it took 0.91 ns. Keep the original
affine operations and recheck if the compiler changes its store combining.

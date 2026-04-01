//
// File: find.cpp
//
// MATLAB Coder version            : 5.4
// C/C++ source code generated on  : 11-Jul-2022 02:18:25
//

// Include Files
#include "find.h"
#include "rt_nonfinite.h"
#include "coder_array.h"

// Function Definitions
//
// Arguments    : coder::array<int, 1U> &in1
//                const coder::array<double, 1U> &in2
//                int in3
//                int in4
//                int in5
// Return Type  : void
//
void b_binary_expand_op(coder::array<int, 1U> &in1,
                        const coder::array<double, 1U> &in2, int in3, int in4,
                        int in5)
{
  coder::array<boolean_T, 1U> b_in2;
  int b_in5;
  int loop_ub;
  int stride_1_0;
  if ((in5 - in4) + 1 == 1) {
    b_in5 = in3 + 1;
  } else {
    b_in5 = (in5 - in4) + 1;
  }
  b_in2.set_size(b_in5);
  b_in5 = (in3 + 1 != 1);
  stride_1_0 = ((in5 - in4) + 1 != 1);
  if ((in5 - in4) + 1 == 1) {
    loop_ub = in3 + 1;
  } else {
    loop_ub = (in5 - in4) + 1;
  }
  for (int i{0}; i < loop_ub; i++) {
    b_in2[i] = (in2[i * b_in5] != in2[in4 + i * stride_1_0]);
  }
  coder::eml_find(b_in2, in1);
}

//
// Arguments    : coder::array<int, 1U> &in1
//                const coder::array<double, 1U> &in2
//                const coder::array<double, 1U> &in3
//                const coder::array<double, 1U> &in4
// Return Type  : void
//
void b_binary_expand_op(coder::array<int, 1U> &in1,
                        const coder::array<double, 1U> &in2,
                        const coder::array<double, 1U> &in3,
                        const coder::array<double, 1U> &in4)
{
  coder::array<boolean_T, 1U> b_in2;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  if (in4.size(0) == 1) {
    i = in3.size(0);
  } else {
    i = in4.size(0);
  }
  b_in2.set_size(i);
  stride_0_0 = (in3.size(0) != 1);
  stride_1_0 = (in4.size(0) != 1);
  if (in4.size(0) == 1) {
    loop_ub = in3.size(0);
  } else {
    loop_ub = in4.size(0);
  }
  for (i = 0; i < loop_ub; i++) {
    b_in2[i] =
        (in2[static_cast<int>(in3[i * stride_0_0]) - 1] - in4[i * stride_1_0] >=
         0.0);
  }
  coder::eml_find(b_in2, in1);
}

//
// Arguments    : const ::coder::array<boolean_T, 1U> &x
//                ::coder::array<int, 1U> &i
// Return Type  : void
//
namespace coder {
void eml_find(const ::coder::array<boolean_T, 1U> &x,
              ::coder::array<int, 1U> &i)
{
  int idx;
  int ii;
  int nx;
  boolean_T exitg1;
  nx = x.size(0);
  idx = 0;
  i.set_size(x.size(0));
  ii = 0;
  exitg1 = false;
  while ((!exitg1) && (ii <= nx - 1)) {
    if (x[ii]) {
      idx++;
      i[idx - 1] = ii + 1;
      if (idx >= nx) {
        exitg1 = true;
      } else {
        ii++;
      }
    } else {
      ii++;
    }
  }
  if (x.size(0) == 1) {
    if (idx == 0) {
      i.set_size(0);
    }
  } else {
    if (idx < 1) {
      idx = 0;
    }
    i.set_size(idx);
  }
}

//
// Arguments    : coder::array<int, 1U> &in1
//                const coder::array<double, 1U> &in2
//                const coder::array<boolean_T, 1U> &in3
// Return Type  : void
//
} // namespace coder
void d_binary_expand_op(coder::array<int, 1U> &in1,
                        const coder::array<double, 1U> &in2,
                        const coder::array<boolean_T, 1U> &in3)
{
  coder::array<boolean_T, 1U> b_in2;
  int i;
  int i1;
  int i2;
  int i3;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  int stride_2_0;
  int stride_3_0;
  i = in2.size(0) - 1;
  loop_ub = in2.size(0) - 1;
  i1 = in3.size(0) - 1;
  i2 = in3.size(0) - 1;
  if (i2 == 1) {
    i3 = i1;
  } else {
    i3 = i2;
  }
  if (i3 == 1) {
    if (loop_ub == 1) {
      i3 = i;
    } else {
      i3 = loop_ub;
    }
  } else if (i2 == 1) {
    i3 = i1;
  } else {
    i3 = i2;
  }
  b_in2.set_size(i3);
  stride_0_0 = (i != 1);
  stride_1_0 = (loop_ub != 1);
  stride_2_0 = (i1 != 1);
  stride_3_0 = (i2 != 1);
  if (i2 == 1) {
    i3 = i1;
  } else {
    i3 = i2;
  }
  if (i3 == 1) {
    if (loop_ub == 1) {
      loop_ub = i;
    }
  } else if (i2 == 1) {
    loop_ub = i1;
  } else {
    loop_ub = i2;
  }
  for (i = 0; i < loop_ub; i++) {
    b_in2[i] = ((in2[i * stride_0_0] != in2[i * stride_1_0 + 1]) &&
                (in3[i * stride_2_0] || in3[i * stride_3_0 + 1]));
  }
  coder::eml_find(b_in2, in1);
}

//
// Arguments    : coder::array<int, 1U> &in1
//                const coder::array<boolean_T, 1U> &in2
//                const coder::array<double, 1U> &in3
// Return Type  : void
//
void e_binary_expand_op(coder::array<int, 1U> &in1,
                        const coder::array<boolean_T, 1U> &in2,
                        const coder::array<double, 1U> &in3)
{
  coder::array<boolean_T, 1U> b_in2;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  if (in3.size(0) == 1) {
    i = in2.size(0);
  } else {
    i = in3.size(0);
  }
  b_in2.set_size(i);
  stride_0_0 = (in2.size(0) != 1);
  stride_1_0 = (in3.size(0) != 1);
  if (in3.size(0) == 1) {
    loop_ub = in2.size(0);
  } else {
    loop_ub = in3.size(0);
  }
  for (i = 0; i < loop_ub; i++) {
    b_in2[i] = (in2[i * stride_0_0] && (in3[i * stride_1_0] > 0.0));
  }
  coder::eml_find(b_in2, in1);
}

//
// File trailer for find.cpp
//
// [EOF]
//

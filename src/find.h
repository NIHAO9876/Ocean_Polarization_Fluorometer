//
// File: find.h
//
// MATLAB Coder version            : 5.4
// C/C++ source code generated on  : 11-Jul-2022 02:18:25
//

#ifndef FIND_H
#define FIND_H

// Include Files
#include "rtwtypes.h"
#include "coder_array.h"
#include <cstddef>
#include <cstdlib>

// Function Declarations
void b_binary_expand_op(coder::array<int, 1U> &in1,
                        const coder::array<double, 1U> &in2, int in3, int in4,
                        int in5);

void b_binary_expand_op(coder::array<int, 1U> &in1,
                        const coder::array<double, 1U> &in2,
                        const coder::array<double, 1U> &in3,
                        const coder::array<double, 1U> &in4);

namespace coder {
void eml_find(const ::coder::array<boolean_T, 1U> &x,
              ::coder::array<int, 1U> &i);

}
void d_binary_expand_op(coder::array<int, 1U> &in1,
                        const coder::array<double, 1U> &in2,
                        const coder::array<boolean_T, 1U> &in3);

void e_binary_expand_op(coder::array<int, 1U> &in1,
                        const coder::array<boolean_T, 1U> &in2,
                        const coder::array<double, 1U> &in3);

#endif
//
// File trailer for find.h
//
// [EOF]
//

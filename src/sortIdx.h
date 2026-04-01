//
// File: sortIdx.h
//
// MATLAB Coder version            : 5.4
// C/C++ source code generated on  : 11-Jul-2022 02:18:25
//

#ifndef SORTIDX_H
#define SORTIDX_H

// Include Files
#include "rtwtypes.h"
#include "coder_array.h"
#include <cstddef>
#include <cstdlib>

// Function Declarations
namespace coder {
namespace internal {
void merge_block(::coder::array<int, 1U> &idx, ::coder::array<int, 1U> &x,
                 int offset, int n, int preSortLevel,
                 ::coder::array<int, 1U> &iwork,
                 ::coder::array<int, 1U> &xwork);

}
} // namespace coder

#endif
//
// File trailer for sortIdx.h
//
// [EOF]
//

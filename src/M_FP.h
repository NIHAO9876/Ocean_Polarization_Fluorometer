//
// File: M_FP.h
//
// MATLAB Coder version            : 5.4
// C/C++ source code generated on  : 11-Jul-2022 02:18:25
//

#ifndef M_FP_H
#define M_FP_H

// Include Files
#include "rtwtypes.h"
#include "coder_array.h"
#include <cstddef>
#include <cstdlib>

// Type Definitions
class M_FP {
public:
  M_FP();
  ~M_FP();
  void my_findpeaks(const coder::array<double, 1U> &Yin, double MinPeakHeight,
                    double MinPeakDistance, double MinPeakWidth,
                    coder::array<double, 1U> &Xpk);
};

#endif
//
// File trailer for M_FP.h
//
// [EOF]
//

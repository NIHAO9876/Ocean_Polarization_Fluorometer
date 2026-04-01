//
// File: M_FP.cpp
//
// MATLAB Coder version            : 5.4
// C/C++ source code generated on  : 11-Jul-2022 02:18:25
//

// Include Files
#include "M_FP.h"
#include "diff.h"
#include "eml_mtimes_helper.h"
#include "eml_setop.h"
#include "find.h"
#include "ixfun.h"
#include "rt_nonfinite.h"
#include "sort.h"
#include "coder_array.h"
#include <cmath>

// Function Declarations
static void binary_expand_op(coder::array<boolean_T, 1U> &in1,
                             const coder::array<double, 1U> &in2,
                             const coder::array<double, 1U> &in3,
                             const coder::array<double, 1U> &in4,
                             const coder::array<int, 1U> &in5, int in6,
                             double in7);

static void c_binary_expand_op(coder::array<boolean_T, 1U> &in1,
                               const coder::array<double, 1U> &in2,
                               const coder::array<double, 1U> &in3,
                               const coder::array<double, 1U> &in4);

static void getLeftBase(const coder::array<double, 1U> &yTemp,
                        const coder::array<double, 1U> &iPeak,
                        const coder::array<double, 1U> &iFinite,
                        const coder::array<double, 1U> &iInflect,
                        coder::array<double, 1U> &iBase,
                        coder::array<double, 1U> &iSaddle);

static void
my_findExtents(const coder::array<double, 1U> &y,
               const coder::array<double, 1U> &x, coder::array<double, 1U> &iPk,
               const coder::array<double, 1U> &iFin,
               const coder::array<double, 1U> &iInf,
               const coder::array<double, 1U> &iInflect, double minW,
               coder::array<double, 1U> &bPk, coder::array<double, 2U> &bxPk,
               coder::array<double, 2U> &byPk, coder::array<double, 2U> &wxPk);

// Function Definitions
//
// Arguments    : coder::array<boolean_T, 1U> &in1
//                const coder::array<double, 1U> &in2
//                const coder::array<double, 1U> &in3
//                const coder::array<double, 1U> &in4
//                const coder::array<int, 1U> &in5
//                int in6
//                double in7
// Return Type  : void
//
static void binary_expand_op(coder::array<boolean_T, 1U> &in1,
                             const coder::array<double, 1U> &in2,
                             const coder::array<double, 1U> &in3,
                             const coder::array<double, 1U> &in4,
                             const coder::array<int, 1U> &in5, int in6,
                             double in7)
{
  coder::array<boolean_T, 1U> b_in1;
  double b_in3;
  double in3_tmp;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in3_tmp = in3[static_cast<int>(in4[in5[in6] - 1]) - 1];
  b_in3 = in3_tmp - in7;
  in3_tmp += in7;
  if (in2.size(0) == 1) {
    i = in1.size(0);
  } else {
    i = in2.size(0);
  }
  b_in1.set_size(i);
  stride_0_0 = (in1.size(0) != 1);
  stride_1_0 = (in2.size(0) != 1);
  if (in2.size(0) == 1) {
    loop_ub = in1.size(0);
  } else {
    loop_ub = in2.size(0);
  }
  for (i = 0; i < loop_ub; i++) {
    double in1_tmp;
    in1_tmp = in2[i * stride_1_0];
    b_in1[i] =
        (in1[i * stride_0_0] || ((in1_tmp >= b_in3) && (in1_tmp <= in3_tmp)));
  }
  in1.set_size(b_in1.size(0));
  loop_ub = b_in1.size(0);
  for (i = 0; i < loop_ub; i++) {
    in1[i] = b_in1[i];
  }
}

//
// Arguments    : coder::array<boolean_T, 1U> &in1
//                const coder::array<double, 1U> &in2
//                const coder::array<double, 1U> &in3
//                const coder::array<double, 1U> &in4
// Return Type  : void
//
static void c_binary_expand_op(coder::array<boolean_T, 1U> &in1,
                               const coder::array<double, 1U> &in2,
                               const coder::array<double, 1U> &in3,
                               const coder::array<double, 1U> &in4)
{
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  if (in4.size(0) == 1) {
    i = in3.size(0);
  } else {
    i = in4.size(0);
  }
  in1.set_size(i);
  stride_0_0 = (in3.size(0) != 1);
  stride_1_0 = (in4.size(0) != 1);
  if (in4.size(0) == 1) {
    loop_ub = in3.size(0);
  } else {
    loop_ub = in4.size(0);
  }
  for (i = 0; i < loop_ub; i++) {
    in1[i] =
        (in2[static_cast<int>(in3[i * stride_0_0]) - 1] - in4[i * stride_1_0] >=
         0.0);
  }
}

//
// Arguments    : const coder::array<double, 1U> &yTemp
//                const coder::array<double, 1U> &iPeak
//                const coder::array<double, 1U> &iFinite
//                const coder::array<double, 1U> &iInflect
//                coder::array<double, 1U> &iBase
//                coder::array<double, 1U> &iSaddle
// Return Type  : void
//
static void getLeftBase(const coder::array<double, 1U> &yTemp,
                        const coder::array<double, 1U> &iPeak,
                        const coder::array<double, 1U> &iFinite,
                        const coder::array<double, 1U> &iInflect,
                        coder::array<double, 1U> &iBase,
                        coder::array<double, 1U> &iSaddle)
{
  coder::array<double, 1U> iValley;
  coder::array<double, 1U> peak;
  coder::array<double, 1U> valley;
  double iv;
  double v;
  unsigned int b_i;
  unsigned int j;
  unsigned int k;
  int loop_ub;
  unsigned int n;
  // --------------------------------------------------------------------------
  //  pre-initialize output base and saddle indices
  iBase.set_size(iPeak.size(0));
  loop_ub = iPeak.size(0);
  for (int i{0}; i < loop_ub; i++) {
    iBase[i] = 0.0;
  }
  iSaddle.set_size(iPeak.size(0));
  loop_ub = iPeak.size(0);
  for (int i{0}; i < loop_ub; i++) {
    iSaddle[i] = 0.0;
  }
  //  table stores the most recently encountered peaks in order of height
  peak.set_size(iFinite.size(0));
  loop_ub = iFinite.size(0);
  for (int i{0}; i < loop_ub; i++) {
    peak[i] = 0.0;
  }
  valley.set_size(iFinite.size(0));
  loop_ub = iFinite.size(0);
  for (int i{0}; i < loop_ub; i++) {
    valley[i] = 0.0;
  }
  iValley.set_size(iFinite.size(0));
  loop_ub = iFinite.size(0);
  for (int i{0}; i < loop_ub; i++) {
    iValley[i] = 0.0;
  }
  n = 0U;
  b_i = 1U;
  j = 1U;
  k = 1U;
  //  pre-initialize v for code generation
  v = rtNaN;
  iv = 1.0;
  while (k <= static_cast<unsigned int>(iPeak.size(0))) {
    double d;
    double d1;
    double isv;
    double p;
    //  walk through the inflections until you reach a peak
    int exitg1;
    do {
      exitg1 = 0;
      d = iInflect[static_cast<int>(b_i) - 1];
      if (d != iFinite[static_cast<int>(j) - 1]) {
        v = yTemp[static_cast<int>(d) - 1];
        iv = d;
        if (std::isnan(v)) {
          //  border seen, start over.
          n = 0U;
        } else {
          //  ignore previously stored peaks with a valley larger than this one
          while ((static_cast<int>(n) > 0) &&
                 (valley[static_cast<int>(n) - 1] > v)) {
            n = static_cast<unsigned int>(static_cast<int>(n) - 1);
          }
        }
        b_i++;
      } else {
        exitg1 = 1;
      }
    } while (exitg1 == 0);
    //  get the peak
    loop_ub = static_cast<int>(iInflect[static_cast<int>(b_i) - 1]) - 1;
    p = yTemp[loop_ub];
    //  keep the smallest valley of all smaller peaks
    while ((static_cast<int>(n) > 0) && (peak[static_cast<int>(n) - 1] < p)) {
      d1 = valley[static_cast<int>(n) - 1];
      if (d1 < v) {
        v = d1;
        iv = iValley[static_cast<int>(n) - 1];
      }
      n = static_cast<unsigned int>(static_cast<int>(n) - 1);
    }
    //  record "saddle" valleys in between equal-height peaks
    isv = iv;
    //  keep seeking smaller valleys until you reach a larger peak
    while ((static_cast<int>(n) > 0) && (peak[static_cast<int>(n) - 1] <= p)) {
      d1 = valley[static_cast<int>(n) - 1];
      if (d1 < v) {
        v = d1;
        iv = iValley[static_cast<int>(n) - 1];
      }
      n = static_cast<unsigned int>(static_cast<int>(n) - 1);
    }
    //  record the new peak and save the index of the valley into the base
    //  and saddle
    n++;
    peak[static_cast<int>(n) - 1] = yTemp[loop_ub];
    valley[static_cast<int>(n) - 1] = v;
    iValley[static_cast<int>(n) - 1] = iv;
    if (d == iPeak[static_cast<int>(k) - 1]) {
      iBase[static_cast<int>(k) - 1] = iv;
      iSaddle[static_cast<int>(k) - 1] = isv;
      k++;
    }
    b_i++;
    j++;
  }
}

//
// findExtents  helper for FINNDPEAKS that finds the extent of each peak
//
//  For internal use only.
//
// Arguments    : const coder::array<double, 1U> &y
//                const coder::array<double, 1U> &x
//                coder::array<double, 1U> &iPk
//                const coder::array<double, 1U> &iFin
//                const coder::array<double, 1U> &iInf
//                const coder::array<double, 1U> &iInflect
//                double minW
//                coder::array<double, 1U> &bPk
//                coder::array<double, 2U> &bxPk
//                coder::array<double, 2U> &byPk
//                coder::array<double, 2U> &wxPk
// Return Type  : void
//
static void
my_findExtents(const coder::array<double, 1U> &y,
               const coder::array<double, 1U> &x, coder::array<double, 1U> &iPk,
               const coder::array<double, 1U> &iFin,
               const coder::array<double, 1U> &iInf,
               const coder::array<double, 1U> &iInflect, double minW,
               coder::array<double, 1U> &bPk, coder::array<double, 2U> &bxPk,
               coder::array<double, 2U> &byPk, coder::array<double, 2U> &wxPk)
{
  coder::array<double, 2U> b_wxPk;
  coder::array<double, 1U> b_bPk;
  coder::array<double, 1U> b_x;
  coder::array<double, 1U> iInfR;
  coder::array<double, 1U> iLeftBase;
  coder::array<double, 1U> iLeftSaddle;
  coder::array<double, 1U> iRightBase;
  coder::array<double, 1U> iRightSaddle;
  coder::array<double, 1U> idx;
  coder::array<double, 1U> yFinite;
  coder::array<int, 1U> ia;
  coder::array<int, 1U> ib;
  coder::array<boolean_T, 1U> b_yFinite;
  double iLeft;
  double xtmp;
  int m;
  int md2;
  int stride;
  // %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
  // %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
  //  Copyright 2007-2021 The MathWorks, Inc.
  //  Temporarily filter out +Inf from the input.
  yFinite.set_size(y.size(0));
  m = y.size(0);
  for (md2 = 0; md2 < m; md2++) {
    yFinite[md2] = y[md2];
  }
  ia.set_size(iInf.size(0));
  m = iInf.size(0);
  for (md2 = 0; md2 < m; md2++) {
    ia[md2] = static_cast<int>(iInf[md2]);
  }
  m = ia.size(0);
  for (md2 = 0; md2 < m; md2++) {
    yFinite[ia[md2] - 1] = rtNaN;
  }
  //  Get the base and left and right indices of each prominence base.
  //  determine the indices that border each finite peak
  // --------------------------------------------------------------------------
  getLeftBase(yFinite, iPk, iFin, iInflect, iLeftBase, iLeftSaddle);
  idx.set_size(iPk.size(0));
  m = iPk.size(0);
  for (md2 = 0; md2 < m; md2++) {
    idx[md2] = iPk[md2];
  }
  m = iPk.size(0) - 1;
  md2 = iPk.size(0) >> 1;
  for (int i{0}; i < md2; i++) {
    xtmp = idx[i];
    stride = m - i;
    idx[i] = idx[stride];
    idx[stride] = xtmp;
  }
  iInfR.set_size(iFin.size(0));
  m = iFin.size(0);
  for (md2 = 0; md2 < m; md2++) {
    iInfR[md2] = iFin[md2];
  }
  m = iFin.size(0) - 1;
  md2 = iFin.size(0) >> 1;
  for (int i{0}; i < md2; i++) {
    xtmp = iInfR[i];
    stride = m - i;
    iInfR[i] = iInfR[stride];
    iInfR[stride] = xtmp;
  }
  b_x.set_size(iInflect.size(0));
  m = iInflect.size(0);
  for (md2 = 0; md2 < m; md2++) {
    b_x[md2] = iInflect[md2];
  }
  m = iInflect.size(0) - 1;
  md2 = iInflect.size(0) >> 1;
  for (int i{0}; i < md2; i++) {
    xtmp = b_x[i];
    stride = m - i;
    b_x[i] = b_x[stride];
    b_x[stride] = xtmp;
  }
  getLeftBase(yFinite, idx, iInfR, b_x, iRightBase, iRightSaddle);
  m = iRightBase.size(0) - 1;
  md2 = iRightBase.size(0) >> 1;
  for (int i{0}; i < md2; i++) {
    xtmp = iRightBase[i];
    stride = m - i;
    iRightBase[i] = iRightBase[stride];
    iRightBase[stride] = xtmp;
  }
  m = iRightSaddle.size(0) - 1;
  md2 = iRightSaddle.size(0) >> 1;
  for (int i{0}; i < md2; i++) {
    xtmp = iRightSaddle[i];
    stride = m - i;
    iRightSaddle[i] = iRightSaddle[stride];
    iRightSaddle[stride] = xtmp;
  }
  idx.set_size(iLeftBase.size(0));
  m = iLeftBase.size(0);
  for (md2 = 0; md2 < m; md2++) {
    idx[md2] = yFinite[static_cast<int>(iLeftBase[md2]) - 1];
  }
  iInfR.set_size(iRightBase.size(0));
  m = iRightBase.size(0);
  for (md2 = 0; md2 < m; md2++) {
    iInfR[md2] = yFinite[static_cast<int>(iRightBase[md2]) - 1];
  }
  if (iLeftBase.size(0) == iRightBase.size(0)) {
    b_bPk.set_size(idx.size(0));
    m = idx.size(0);
    for (md2 = 0; md2 < m; md2++) {
      xtmp = idx[md2];
      iLeft = iInfR[md2];
      b_bPk[md2] = std::fmax(xtmp, iLeft);
    }
  } else {
    coder::internal::expand_max(idx, iInfR, b_bPk);
  }
  //  Keep only those indices with at least the specified prominence.
  //  compute the prominence of each peak
  // --------------------------------------------------------------------------
  //  keep those that are above the specified prominence
  if (iPk.size(0) == b_bPk.size(0)) {
    b_yFinite.set_size(iPk.size(0));
    m = iPk.size(0);
    for (md2 = 0; md2 < m; md2++) {
      b_yFinite[md2] =
          (yFinite[static_cast<int>(iPk[md2]) - 1] - b_bPk[md2] >= 0.0);
    }
    coder::eml_find(b_yFinite, ia);
  } else {
    b_binary_expand_op(ia, yFinite, iPk, b_bPk);
  }
  idx.set_size(ia.size(0));
  m = ia.size(0);
  for (md2 = 0; md2 < m; md2++) {
    idx[md2] = ia[md2];
  }
  iLeftBase.set_size(idx.size(0));
  m = idx.size(0);
  for (md2 = 0; md2 < m; md2++) {
    iLeftBase[md2] = iPk[static_cast<int>(idx[md2]) - 1];
  }
  iPk.set_size(iLeftBase.size(0));
  m = iLeftBase.size(0);
  for (md2 = 0; md2 < m; md2++) {
    iPk[md2] = iLeftBase[md2];
  }
  bPk.set_size(idx.size(0));
  m = idx.size(0);
  for (md2 = 0; md2 < m; md2++) {
    bPk[md2] = b_bPk[static_cast<int>(idx[md2]) - 1];
  }
  b_bPk.set_size(bPk.size(0));
  m = bPk.size(0);
  for (md2 = 0; md2 < m; md2++) {
    b_bPk[md2] = bPk[md2];
  }
  iLeftBase.set_size(idx.size(0));
  m = idx.size(0);
  for (md2 = 0; md2 < m; md2++) {
    iLeftBase[md2] = iLeftSaddle[static_cast<int>(idx[md2]) - 1];
  }
  iLeftSaddle.set_size(iLeftBase.size(0));
  m = iLeftBase.size(0);
  for (md2 = 0; md2 < m; md2++) {
    iLeftSaddle[md2] = iLeftBase[md2];
  }
  iLeftBase.set_size(idx.size(0));
  m = idx.size(0);
  for (md2 = 0; md2 < m; md2++) {
    iLeftBase[md2] = iRightSaddle[static_cast<int>(idx[md2]) - 1];
  }
  iRightSaddle.set_size(iLeftBase.size(0));
  m = iLeftBase.size(0);
  for (md2 = 0; md2 < m; md2++) {
    iRightSaddle[md2] = iLeftBase[md2];
  }
  //  Get the x-coordinates of the half-height width borders of each peak.
  // --------------------------------------------------------------------------
  if (iPk.size(0) == 0) {
    //  no peaks.  define empty containers
    idx.set_size(0);
    iLeftSaddle.set_size(0);
    iRightSaddle.set_size(0);
  } else {
    //  use the prominence base
    idx.set_size(b_bPk.size(0));
    m = b_bPk.size(0);
    for (md2 = 0; md2 < m; md2++) {
      idx[md2] = b_bPk[md2];
    }
    //  border the width by the saddle of the peak
  }
  //  get the width boundaries of each peak
  // --------------------------------------------------------------------------
  b_wxPk.set_size(iPk.size(0), 2);
  m = iPk.size(0) << 1;
  for (md2 = 0; md2 < m; md2++) {
    b_wxPk[md2] = 0.0;
  }
  //  interpolate both the left and right bounds clamping at borders
  md2 = iPk.size(0);
  for (int i{0}; i < md2; i++) {
    double b_xc_tmp;
    double c_xc_tmp;
    double refHeight;
    double xc_tmp;
    //  compute the desired reference level at half-height or half-prominence
    stride = static_cast<int>(iPk[i]) - 1;
    xtmp = yFinite[stride] + idx[i];
    refHeight = xtmp / 2.0;
    //  compute the index of the left-intercept at half max
    iLeft = iPk[i];
    //  decrement index until you pass under the reference height or pass the
    //  index of the left border, whichever comes first
    // --------------------------------------------------------------------------
    while ((iLeft >= iLeftSaddle[i]) &&
           (yFinite[static_cast<int>(iLeft) - 1] > refHeight)) {
      iLeft--;
    }
    if (iLeft < iLeftSaddle[i]) {
      b_wxPk[i] = x[static_cast<int>(iLeftSaddle[i]) - 1];
    } else {
      //  interpolate between points (xa,ya) and (xb,yb) to find (xc,
      //  0.5*(yc-yc)).
      // --------------------------------------------------------------------------
      xc_tmp = yFinite[static_cast<int>(iLeft) - 1];
      b_xc_tmp = x[static_cast<int>(iLeft) - 1];
      c_xc_tmp = x[static_cast<int>(iLeft + 1.0) - 1];
      xtmp =
          b_xc_tmp + (c_xc_tmp - b_xc_tmp) * (0.5 * xtmp - xc_tmp) /
                         (yFinite[static_cast<int>(iLeft + 1.0) - 1] - xc_tmp);
      //  invoke L'Hospital's rule when -Inf is encountered.
      if (std::isnan(xtmp)) {
        //  yc and yb are guaranteed to be finite.
        if (std::isinf(idx[i])) {
          //  both ya and bc are -Inf.
          xtmp = 0.5 * (b_xc_tmp + c_xc_tmp);
        } else {
          //  only ya is -Inf.
          xtmp = c_xc_tmp;
        }
      }
      b_wxPk[i] = xtmp;
    }
    //  compute the index of the right-intercept
    xtmp = iPk[i];
    //  increment index until you pass under the reference height or pass the
    //  index of the right border, whichever comes first
    // --------------------------------------------------------------------------
    while ((xtmp <= iRightSaddle[i]) &&
           (yFinite[static_cast<int>(xtmp) - 1] > refHeight)) {
      xtmp++;
    }
    if (xtmp > iRightSaddle[i]) {
      b_wxPk[i + b_wxPk.size(0)] = x[static_cast<int>(iRightSaddle[i]) - 1];
    } else {
      //  interpolate between points (xa,ya) and (xb,yb) to find (xc,
      //  0.5*(yc-yc)).
      // --------------------------------------------------------------------------
      xc_tmp = yFinite[static_cast<int>(xtmp) - 1];
      b_xc_tmp = x[static_cast<int>(xtmp) - 1];
      c_xc_tmp = x[static_cast<int>(xtmp - 1.0) - 1];
      xtmp =
          b_xc_tmp + (c_xc_tmp - b_xc_tmp) *
                         (0.5 * (yFinite[stride] + idx[i]) - xc_tmp) /
                         (yFinite[static_cast<int>(xtmp - 1.0) - 1] - xc_tmp);
      //  invoke L'Hospital's rule when -Inf is encountered.
      if (std::isnan(xtmp)) {
        //  yc and yb are guaranteed to be finite.
        if (std::isinf(idx[i])) {
          //  both ya and bc are -Inf.
          xtmp = 0.5 * (b_xc_tmp + c_xc_tmp);
        } else {
          //  only ya is -Inf.
          xtmp = c_xc_tmp;
        }
      }
      b_wxPk[i + b_wxPk.size(0)] = xtmp;
    }
  }
  //  Merge finite and infinite peaks together into one list.
  // --------------------------------------------------------------------------
  coder::do_vectors(iPk, iInf, iRightBase, ia, ib);
  //  create map of new indices to old indices
  coder::b_do_vectors(iRightBase, iPk, idx, ia, ib);
  iLeftBase.set_size(ia.size(0));
  m = ia.size(0);
  for (md2 = 0; md2 < m; md2++) {
    iLeftBase[md2] = ia[md2];
  }
  coder::b_do_vectors(iRightBase, iInf, idx, ia, ib);
  b_x.set_size(ia.size(0));
  m = ia.size(0);
  for (md2 = 0; md2 < m; md2++) {
    b_x[md2] = ia[md2];
  }
  //  prevent row concatenation when iPk and iInf both have less than one
  //  element
  //  compute prominence base
  bPk.set_size(iRightBase.size(0));
  m = iRightBase.size(0);
  for (md2 = 0; md2 < m; md2++) {
    bPk[md2] = 0.0;
  }
  m = b_bPk.size(0);
  for (md2 = 0; md2 < m; md2++) {
    bPk[static_cast<int>(iLeftBase[md2]) - 1] = b_bPk[md2];
  }
  ia.set_size(b_x.size(0));
  m = b_x.size(0);
  for (md2 = 0; md2 < m; md2++) {
    ia[md2] = static_cast<int>(b_x[md2]);
  }
  m = ia.size(0);
  for (md2 = 0; md2 < m; md2++) {
    bPk[ia[md2] - 1] = 0.0;
  }
  //  compute indices of left and right infinite borders
  idx.set_size(iInf.size(0));
  m = iInf.size(0);
  for (md2 = 0; md2 < m; md2++) {
    iLeft = iInf[md2] - 1.0;
    idx[md2] = std::fmax(1.0, iLeft);
  }
  iInfR.set_size(iInf.size(0));
  m = iInf.size(0);
  for (md2 = 0; md2 < m; md2++) {
    xtmp = iInf[md2] + 1.0;
    stride = x.size(0);
    iInfR[md2] = std::fmin(xtmp, static_cast<double>(stride));
  }
  //  copy out x- values of the left and right prominence base
  //  set each base border of an infinite peaks halfway between itself and
  //  the next adjacent sample
  bxPk.set_size(iRightBase.size(0), 2);
  m = iRightBase.size(0) << 1;
  for (md2 = 0; md2 < m; md2++) {
    bxPk[md2] = 0.0;
  }
  m = iLeftSaddle.size(0);
  for (md2 = 0; md2 < m; md2++) {
    bxPk[static_cast<int>(iLeftBase[md2]) - 1] =
        x[static_cast<int>(iLeftSaddle[md2]) - 1];
  }
  m = iRightSaddle.size(0);
  for (md2 = 0; md2 < m; md2++) {
    bxPk[(static_cast<int>(iLeftBase[md2]) + bxPk.size(0)) - 1] =
        x[static_cast<int>(iRightSaddle[md2]) - 1];
  }
  if (iInf.size(0) == idx.size(0)) {
    m = iInf.size(0);
    for (md2 = 0; md2 < m; md2++) {
      bxPk[static_cast<int>(b_x[md2]) - 1] =
          0.5 * (x[static_cast<int>(iInf[md2]) - 1] +
                 x[static_cast<int>(idx[md2]) - 1]);
    }
  } else {
    f_binary_expand_op(bxPk, b_x, x, iInf, idx);
  }
  if (iInf.size(0) == iInfR.size(0)) {
    m = iInf.size(0);
    for (md2 = 0; md2 < m; md2++) {
      bxPk[(static_cast<int>(b_x[md2]) + bxPk.size(0)) - 1] =
          0.5 * (x[static_cast<int>(iInf[md2]) - 1] +
                 x[static_cast<int>(iInfR[md2]) - 1]);
    }
  } else {
    b_binary_expand_op(bxPk, b_x, x, iInf, iInfR);
  }
  //  copy out y- values of the left and right prominence base
  byPk.set_size(iRightBase.size(0), 2);
  m = iRightBase.size(0) << 1;
  for (md2 = 0; md2 < m; md2++) {
    byPk[md2] = 0.0;
  }
  m = iLeftSaddle.size(0);
  for (md2 = 0; md2 < m; md2++) {
    byPk[static_cast<int>(iLeftBase[md2]) - 1] =
        y[static_cast<int>(iLeftSaddle[md2]) - 1];
  }
  m = iRightSaddle.size(0);
  for (md2 = 0; md2 < m; md2++) {
    byPk[(static_cast<int>(iLeftBase[md2]) + byPk.size(0)) - 1] =
        y[static_cast<int>(iRightSaddle[md2]) - 1];
  }
  m = idx.size(0);
  for (md2 = 0; md2 < m; md2++) {
    byPk[static_cast<int>(b_x[md2]) - 1] = y[static_cast<int>(idx[md2]) - 1];
  }
  m = iInfR.size(0);
  for (md2 = 0; md2 < m; md2++) {
    byPk[(static_cast<int>(b_x[md2]) + byPk.size(0)) - 1] =
        y[static_cast<int>(iInfR[md2]) - 1];
  }
  //  copy out x- values of the width borders
  //  set each width borders of an infinite peaks halfway between itself and
  //  the next adjacent sample
  wxPk.set_size(iRightBase.size(0), 2);
  m = iRightBase.size(0) << 1;
  for (md2 = 0; md2 < m; md2++) {
    wxPk[md2] = 0.0;
  }
  m = b_wxPk.size(0);
  for (md2 = 0; md2 < 2; md2++) {
    for (stride = 0; stride < m; stride++) {
      wxPk[(static_cast<int>(iLeftBase[stride]) + wxPk.size(0) * md2) - 1] =
          b_wxPk[stride + b_wxPk.size(0) * md2];
    }
  }
  if (iInf.size(0) == idx.size(0)) {
    m = iInf.size(0);
    for (md2 = 0; md2 < m; md2++) {
      wxPk[static_cast<int>(b_x[md2]) - 1] =
          0.5 * (x[static_cast<int>(iInf[md2]) - 1] +
                 x[static_cast<int>(idx[md2]) - 1]);
    }
  } else {
    f_binary_expand_op(wxPk, b_x, x, iInf, idx);
  }
  if (iInf.size(0) == iInfR.size(0)) {
    m = iInf.size(0);
    for (md2 = 0; md2 < m; md2++) {
      wxPk[(static_cast<int>(b_x[md2]) + wxPk.size(0)) - 1] =
          0.5 * (x[static_cast<int>(iInf[md2]) - 1] +
                 x[static_cast<int>(iInfR[md2]) - 1]);
    }
  } else {
    b_binary_expand_op(wxPk, b_x, x, iInf, iInfR);
  }
  //  Keep only those in the range minW < w < maxW.
  // --------------------------------------------------------------------------
  if (iRightBase.size(0) != 0) {
    //  compute the width of each peak and extract the matching indices
    idx.set_size(wxPk.size(0));
    if (wxPk.size(0) != 0) {
      stride = wxPk.size(0);
      for (m = 0; m < stride; m++) {
        idx[m] = wxPk[m + stride] - wxPk[m];
      }
    }
    b_yFinite.set_size(idx.size(0));
    m = idx.size(0);
    for (md2 = 0; md2 < m; md2++) {
      b_yFinite[md2] = ((minW <= idx[md2]) && (idx[md2] <= 4.294967296E+9));
    }
    coder::eml_find(b_yFinite, ia);
    idx.set_size(ia.size(0));
    m = ia.size(0);
    for (md2 = 0; md2 < m; md2++) {
      idx[md2] = ia[md2];
    }
    //  fetch the surviving peaks
    iLeftBase.set_size(idx.size(0));
    m = idx.size(0);
    for (md2 = 0; md2 < m; md2++) {
      iLeftBase[md2] = iRightBase[static_cast<int>(idx[md2]) - 1];
    }
    iRightBase.set_size(iLeftBase.size(0));
    m = iLeftBase.size(0);
    for (md2 = 0; md2 < m; md2++) {
      iRightBase[md2] = iLeftBase[md2];
    }
    b_bPk.set_size(idx.size(0));
    m = idx.size(0);
    for (md2 = 0; md2 < m; md2++) {
      b_bPk[md2] = bPk[static_cast<int>(idx[md2]) - 1];
    }
    bPk.set_size(b_bPk.size(0));
    m = b_bPk.size(0);
    for (md2 = 0; md2 < m; md2++) {
      bPk[md2] = b_bPk[md2];
    }
    b_wxPk.set_size(idx.size(0), 2);
    m = idx.size(0);
    for (md2 = 0; md2 < 2; md2++) {
      for (stride = 0; stride < m; stride++) {
        b_wxPk[stride + b_wxPk.size(0) * md2] =
            bxPk[(static_cast<int>(idx[stride]) + bxPk.size(0) * md2) - 1];
      }
    }
    bxPk.set_size(b_wxPk.size(0), 2);
    m = b_wxPk.size(0) * 2;
    for (md2 = 0; md2 < m; md2++) {
      bxPk[md2] = b_wxPk[md2];
    }
    b_wxPk.set_size(idx.size(0), 2);
    m = idx.size(0);
    for (md2 = 0; md2 < 2; md2++) {
      for (stride = 0; stride < m; stride++) {
        b_wxPk[stride + b_wxPk.size(0) * md2] =
            byPk[(static_cast<int>(idx[stride]) + byPk.size(0) * md2) - 1];
      }
    }
    byPk.set_size(b_wxPk.size(0), 2);
    m = b_wxPk.size(0) * 2;
    for (md2 = 0; md2 < m; md2++) {
      byPk[md2] = b_wxPk[md2];
    }
    b_wxPk.set_size(idx.size(0), 2);
    m = idx.size(0);
    for (md2 = 0; md2 < 2; md2++) {
      for (stride = 0; stride < m; stride++) {
        b_wxPk[stride + b_wxPk.size(0) * md2] =
            wxPk[(static_cast<int>(idx[stride]) + wxPk.size(0) * md2) - 1];
      }
    }
    wxPk.set_size(b_wxPk.size(0), 2);
    m = b_wxPk.size(0) * 2;
    for (md2 = 0; md2 < m; md2++) {
      wxPk[md2] = b_wxPk[md2];
    }
  }
  iPk.set_size(iRightBase.size(0));
  m = iRightBase.size(0);
  for (md2 = 0; md2 < m; md2++) {
    iPk[md2] = iRightBase[md2];
  }
}

//
// Arguments    : void
// Return Type  : void
//
M_FP::M_FP() = default;

//
// Arguments    : void
// Return Type  : void
//
M_FP::~M_FP() = default;

//
// FINDPEAKS Find local peaks in data
//    PKS = FINDPEAKS(Y) finds local peaks in the data vector Y. A local peak
//    is defined as a data sample which is either larger than the two
//    neighboring samples or is equal to Inf.
//
//    [PKS,LOCS] = FINDPEAKS(Y) also returns the indices LOCS at which the
//    peaks occur.
//
//    [PKS,LOCS] = FINDPEAKS(Y,X) specifies X as the location vector of data
//    vector Y. X must be a strictly increasing vector of the same length as
//    Y. LOCS returns the corresponding value of X for each peak detected.
//    If X is omitted, then X will correspond to the indices of Y.
//
//    [PKS,LOCS] = FINDPEAKS(Y,Fs) specifies the sample rate, Fs, as a
//    positive scalar, where the first sample instant of Y corresponds to a
//    time of zero.
//
//    [...] = FINDPEAKS(...,'MinPeakHeight',MPH) finds only those peaks that
//    are greater than the minimum peak height, MPH. MPH is a real-valued
//    scalar. The default value of MPH is -Inf.
//
//    [...] = FINDPEAKS(...,'MinPeakProminence',MPP) finds peaks guaranteed
//    to have a vertical drop of more than MPP from the peak on both sides
//    without encountering either the end of the signal or a larger
//    intervening peak. The default value of MPP is zero.
//
//    [...] = FINDPEAKS(...,'Threshold',TH) finds peaks that are at least
//    greater than both adjacent samples by the threshold, TH. TH is a
//    real-valued scalar greater than or equal to zero. The default value of
//    TH is zero.
//
//    FINDPEAKS(...,'WidthReference',WR) estimates the width of the peak as
//    the distance between the points where the signal intercepts a
//    horizontal reference line. The points are found by linear
//    interpolation. The height of the line is selected using the criterion
//    specified in WR:
//
//     'halfprom' - the reference line is positioned beneath the peak at a
//        vertical distance equal to half the peak prominence.
//
//     'halfheight' - the reference line is positioned at one-half the peak
//        height. The line is truncated if any of its intercept points lie
//        beyond the borders of the peaks selected by the 'MinPeakHeight',
//        'MinPeakProminence' and 'Threshold' parameters. The border between
//        peaks is defined by the horizontal position of the lowest valley
//        between them. Peaks with heights less than zero are discarded.
//
//     The default value of WR is 'halfprom'.
//
//    [...] = FINDPEAKS(...,'MinPeakWidth',MINW) finds peaks whose width is
//    at least MINW. The default value of MINW is zero.
//
//    [...] = FINDPEAKS(...,'MaxPeakWidth',MAXW) finds peaks whose width is
//    at most MAXW. The default value of MAXW is Inf.
//
//    [...] = FINDPEAKS(...,'MinPeakDistance',MPD) finds peaks separated by
//    more than the minimum peak distance, MPD. This parameter may be
//    specified to ignore smaller peaks that may occur in close proximity to
//    a large local peak. For example, if a large local peak occurs at LOC,
//    then all smaller peaks in the range [N-MPD, N+MPD] are ignored. If not
//    specified, MPD is assigned a value of zero.
//
//    [...] = FINDPEAKS(...,'SortStr',DIR) specifies the direction of sorting
//    of peaks. DIR can take values of 'ascend', 'descend' or 'none'. If not
//    specified, DIR takes the value of 'none' and the peaks are returned in
//    the order of their occurrence.
//
//    [...] = FINDPEAKS(...,'NPeaks',NP) specifies the maximum number of peaks
//    to be found. NP is an integer greater than zero. If not specified, all
//    peaks are returned. Use this parameter in conjunction with setting the
//    sort direction to 'descend' to return the NP largest peaks. (see
//    'SortStr')
//
//    [PKS,LOCS,W] = FINDPEAKS(...) returns the width, W, of each peak by
//    linear interpolation of the left- and right- intercept points to the
//    reference defined by 'WidthReference'.
//
//    [PKS,LOCS,W,P] = FINDPEAKS(...) returns the prominence, P, of each
//    peak.
//
//    FINDPEAKS(...) without output arguments plots the signal and the peak
//    values it finds
//
//    FINDPEAKS(...,'Annotate',PLOTSTYLE) will annotate a plot of the
//    signal with PLOTSTYLE. If PLOTSTYLE is 'peaks' the peaks will be
//    plotted. If PLOTSTYLE is 'extents' the signal, peak values, widths,
//    prominences of each peak will be annotated. 'Annotate' will be ignored
//    if called with output arguments. The default value of PLOTSTYLE is
//    'peaks'.
//
//    % Example 1:
//    %   Plot the Zurich numbers of sunspot activity from years 1700-1987
//    %   and identify all local maxima at least six years apart
//    load sunspot.dat
//    findpeaks(sunspot(:,2),sunspot(:,1),'MinPeakDistance',6)
//    xlabel('Year');
//    ylabel('Zurich number');
//
//    % Example 2:
//    %   Plot peak values of an audio signal that drop at least 1V on either
//    %   side without encountering values larger than the peak.
//    load mtlb
//    findpeaks(mtlb,Fs,'MinPeakProminence',1)
//
//    % Example 3:
//    %   Plot all peaks of a chirp signal whose widths are between .5 and 1
//    %   milliseconds.
//    Fs = 44.1e3; N = 1000;
//    x = sin(2*pi*(1:N)/N + (10*(1:N)/N).^2);
//    findpeaks(x,Fs,'MinPeakWidth',.5e-3,'MaxPeakWidth',1e-3, ...
//              'Annotate','extents')
//
//    See also MAX, FINDSIGNAL, FINDCHANGEPTS.
//
// Arguments    : const coder::array<double, 1U> &Yin
//                double MinPeakHeight
//                double MinPeakDistance
//                double MinPeakWidth
//                coder::array<double, 1U> &Xpk
// Return Type  : void
//
void M_FP::my_findpeaks(const coder::array<double, 1U> &Yin,
                        double MinPeakHeight, double MinPeakDistance,
                        double MinPeakWidth, coder::array<double, 1U> &Xpk)
{
  coder::array<double, 2U> bxPk;
  coder::array<double, 2U> byPk;
  coder::array<double, 2U> wxPk;
  coder::array<double, 1U> b_iPk;
  coder::array<double, 1U> b_x;
  coder::array<double, 1U> base;
  coder::array<double, 1U> iInfinite;
  coder::array<double, 1U> iPk;
  coder::array<double, 1U> yTemp;
  coder::array<unsigned int, 2U> x;
  coder::array<int, 2U> y;
  coder::array<unsigned int, 1U> iTemp;
  coder::array<int, 1U> idx;
  coder::array<int, 1U> iwork;
  coder::array<int, 1U> r;
  coder::array<int, 1U> sortIdx;
  coder::array<boolean_T, 1U> b_yTemp;
  coder::array<boolean_T, 1U> yFinite;
  double c_x;
  int b_i;
  int i;
  int j;
  int k;
  int nx;
  int p;
  int pEnd;
  int q;
  int qEnd;
  //    Copyright 2007-2021 The MathWorks, Inc.
  //  extract the parameters from the input argument list
  //  [y,yIsRow,x,xIsRow,minH,minP,minW,maxW,minD,minT,maxN,sortDir,annotate,refW]
  //  ...
  //    = parse_inputs(isInMATLAB,Yin,varargin{:});
  if (Yin.size(0) < 1) {
    x.set_size(1, 0);
  } else {
    x.set_size(1, Yin.size(0));
    p = Yin.size(0) - 1;
    for (i = 0; i <= p; i++) {
      x[i] = i + 1U;
    }
  }
  b_x.set_size(x.size(1));
  p = x.size(1);
  for (i = 0; i < p; i++) {
    b_x[i] = x[i];
  }
  //  indicate if we need to compute the extent of a peak
  //  find indices of all finite and infinite peaks and the inflection points
  //  fetch indices all infinite peaks
  // --------------------------------------------------------------------------
  //  function [y,yIsRow,x,xIsRow,Ph,Pp,Wmin,Wmax,Pd,Th,NpOut,Str,Ann,Ref] =
  //  parse_inputs(isInMATLAB,Yin,varargin)
  //
  //  % Validate input signal
  //  validateattributes(Yin,{'double','single'},{'nonempty','real','vector'},...
  //      'findpeaks','Y');
  //  y = Yin(:);
  //  M = length(y);
  //
  //  if isInMATLAB
  //      if M < 3
  //          %error(message('signal:findpeaks:emptyDataSet'));
  //      end
  //      yIsRow = isrow(Yin);
  //  else
  //      my_assert(M >= 3,'signal:findpeaks:emptyDataSet');
  //      % To return row vectors we require Yin to be a row vector *type*, i.e.
  //      % length(size(y)) == 2, size(y,1) is constant 1, and size(y,2) ==
  //      % length(y). Otherwise, the output allocation might be O(n^2) instead
  //      % of O(n).
  //      yIsRow = my_isConst(isrow(Yin)) && isrow(Yin);
  //  end
  //
  //  % indicate if the user specified an Fs or X
  //  hasX = ~isempty(varargin) && (isnumeric(varargin{1}) || ...
  //    isInMATLAB && isdatetime(varargin{1}) && length(varargin{1})>1);
  //
  //  if hasX
  //    startArg = 2;
  //    if isInMATLAB
  //        FsSupplied = isscalar(varargin{1});
  //    else
  //        FsSupplied = my_isConst(isscalar(varargin{1})) &&
  //        isscalar(varargin{1});
  //    end
  //    if FsSupplied
  //      % Fs
  //      Fs1 = varargin{1};
  //      validateattributes(Fs1,{'numeric'},{'real','finite','positive'},'findpeaks','Fs');
  //      Fs = double(Fs1(1));
  //      x = (0:M-1).'/Fs;
  //      xIsRow = yIsRow;
  //    else
  //      % X
  //      Xin1 = varargin{1};
  //
  //      if isnumeric(Xin1)
  //        validateattributes(Xin1,{'numeric'},{'real','finite','vector','increasing'},'findpeaks','X');
  //        Xin = double(Xin1);
  //      else % isdatetime(Xin)
  //        validateattributes(seconds(Xin1-Xin1(1)),{'double'},{'real','finite','vector','increasing'},'findpeaks','X');
  //        Xin = Xin1;
  //      end
  //
  //      if isInMATLAB
  //          if length(Xin) ~= M
  //              %throwAsCaller(MException(message('signal:findpeaks:mismatchYX')));
  //          end
  //          xIsRow = isrow(Xin);
  //      else
  //          my_assert(length(Xin) == M, ...
  //              'signal:findpeaks:mismatchYX');
  //          xIsRow = my_isConst(isrow(Xin)) && isrow(Xin);
  //      end
  //      x = Xin(:);
  //    end
  //  else
  //    startArg = 1;
  //    % unspecified, use index vector
  //    x = (1:M).';
  //    xIsRow = yIsRow;
  //  end
  //
  //  %#function dspopts.findpeaks
  //  %if isInMATLAB
  //      %p = getParser();
  //      %parse(p,varargin{startArg:end});
  //      %Ph = p.Results.MinPeakHeight;
  //      %Pp = p.Results.MinPeakProminence;
  //      %Wmin = p.Results.MinPeakWidth;
  //      %Wmax = p.Results.MaxPeakWidth;
  //      %Pd = p.Results.MinPeakDistance;
  //      %Th = p.Results.Threshold;
  //      %Np = p.Results.NPeaks;
  //      %Str = p.Results.SortStr;
  //      %Ann = p.Results.Annotate;
  //      %Ref = p.Results.WidthReference;
  //  %else
  //      defaultMinPeakHeight = -inf;
  //      defaultMinPeakProminence = 0;
  //      defaultMinPeakWidth = 0;
  //      defaultMaxPeakWidth = Inf;
  //      defaultMinPeakDistance = 0;
  //      defaultThreshold = 0;
  //      defaultNPeaks = [];
  //      defaultSortStr = 'none';
  //      defaultAnnotate = 'peaks';
  //      defaultWidthReference = 'halfprom';
  //
  //      parms = struct('MinPeakHeight',uint32(0), ...
  //                  'MinPeakProminence',uint32(0), ...
  //                  'MinPeakWidth',uint32(0), ...
  //                  'MaxPeakWidth',uint32(0), ...
  //                  'MinPeakDistance',uint32(0), ...
  //                  'Threshold',uint32(0), ...
  //                  'NPeaks',uint32(0), ...
  //                  'SortStr',uint32(0), ...
  //                  'Annotate',uint32(0), ...
  //                  'WidthReference',uint32(0));
  //      pstruct = eml_parse_parameter_inputs(parms,[],varargin{startArg:end});
  //      Ph =
  //      eml_get_parameter_value(pstruct.MinPeakHeight,defaultMinPeakHeight,varargin{startArg:end});
  //      Pp =
  //      eml_get_parameter_value(pstruct.MinPeakProminence,defaultMinPeakProminence,varargin{startArg:end});
  //      Wmin =
  //      eml_get_parameter_value(pstruct.MinPeakWidth,defaultMinPeakWidth,varargin{startArg:end});
  //      Wmax =
  //      eml_get_parameter_value(pstruct.MaxPeakWidth,defaultMaxPeakWidth,varargin{startArg:end});
  //      Pd =
  //      eml_get_parameter_value(pstruct.MinPeakDistance,defaultMinPeakDistance,varargin{startArg:end});
  //      Th =
  //      eml_get_parameter_value(pstruct.Threshold,defaultThreshold,varargin{startArg:end});
  //      Np =
  //      eml_get_parameter_value(pstruct.NPeaks,defaultNPeaks,varargin{startArg:end});
  //      Str =
  //      eml_get_parameter_value(pstruct.SortStr,defaultSortStr,varargin{startArg:end});
  //      Ann =
  //      eml_get_parameter_value(pstruct.Annotate,defaultAnnotate,varargin{startArg:end});
  //      Ref =
  //      eml_get_parameter_value(pstruct.WidthReference,defaultWidthReference,varargin{startArg:end});
  //  %end
  //
  //  % limit the number of peaks to the number of input samples
  //  %if isempty(Np)
  //      % = M;
  //  %else
  //      %NpOut = Np;
  //  %end
  //
  //  % ignore peaks below zero when using halfheight width reference
  //  %if strcmp(Ref,'halfheight')
  //    %Ph = max(Ph,0);
  //  %end
  //
  //  %validateattributes(Ph,{'numeric'},{'real','scalar','nonempty'},'findpeaks','MinPeakHeight');
  //  %if isnumeric(x)
  //    %validateattributes(Pd,{'numeric'},{'real','scalar','nonempty','nonnegative','<',x(M)-x(1)},'findpeaks','MinPeakDistance');
  //  %else
  //    %if isInMATLAB && isduration(Pd)
  //      %validateattributes(seconds(Pd),{'numeric'},{'real','scalar','nonempty','nonnegative'},'findpeaks','MinPeakDistance');
  //    %else
  //      %validateattributes(Pd,{'numeric'},{'real','scalar','nonempty','nonnegative'},'findpeaks','MinPeakDistance');
  //    %end
  //  %end
  //  %validateattributes(Pp,{'numeric'},{'real','scalar','nonempty','nonnegative'},'findpeaks','MinPeakProminence');
  //  %if isInMATLAB && isduration(Wmin)
  //    %validateattributes(seconds(Wmin),{'numeric'},{'real','scalar','finite','nonempty','nonnegative'},'findpeaks','MinPeakWidth');
  //  %else
  //    %validateattributes(Wmin,{'numeric'},{'real','scalar','finite','nonempty','nonnegative'},'findpeaks','MinPeakWidth');
  //  %end
  //  %if isInMATLAB && isduration(Wmax)
  //    %validateattributes(seconds(Wmax),{'numeric'},{'real','scalar','nonnan','nonempty','nonnegative'},'findpeaks','MaxPeakWidth');
  //  %else
  //    %validateattributes(Wmax,{'numeric'},{'real','scalar','nonnan','nonempty','nonnegative'},'findpeaks','MaxPeakWidth');
  //  %end
  //  %if isInMATLAB && isduration(Pd)
  //    %validateattributes(seconds(Pd),{'numeric'},{'real','scalar','nonempty','nonnegative'},'findpeaks','MinPeakDistance');
  //  %else
  //    %validateattributes(Pd,{'numeric'},{'real','scalar','nonempty','nonnegative'},'findpeaks','MinPeakDistance');
  //  %end
  //  validateattributes(Th,{'numeric'},{'real','scalar','nonempty','nonnegative'},'findpeaks','Threshold');
  //  validateattributes(NpOut,{'numeric'},{'real','scalar','nonempty','integer','positive'},'findpeaks','NPeaks');
  //  Str =
  //  validatestring(Str,{'ascend','none','descend'},'findpeaks','SortStr'); Ann
  //  = validatestring(Ann,{'peaks','extents'},'findpeaks','SortStr'); Ref =
  //  validatestring(Ref,{'halfprom','halfheight'},'findpeaks','WidthReference');
  // --------------------------------------------------------------------------
  yFinite.set_size(Yin.size(0));
  p = Yin.size(0);
  for (i = 0; i < p; i++) {
    yFinite[i] = std::isinf(Yin[i]);
  }
  if (yFinite.size(0) == Yin.size(0)) {
    p = yFinite.size(0);
    for (i = 0; i < p; i++) {
      yFinite[i] = (yFinite[i] && (Yin[i] > 0.0));
    }
    coder::eml_find(yFinite, idx);
  } else {
    e_binary_expand_op(idx, yFinite, Yin);
  }
  iInfinite.set_size(idx.size(0));
  p = idx.size(0);
  for (i = 0; i < p; i++) {
    iInfinite[i] = idx[i];
  }
  //  temporarily remove all +Inf values
  yTemp.set_size(Yin.size(0));
  p = Yin.size(0);
  for (i = 0; i < p; i++) {
    yTemp[i] = Yin[i];
  }
  idx.set_size(iInfinite.size(0));
  p = iInfinite.size(0);
  for (i = 0; i < p; i++) {
    idx[i] = static_cast<int>(iInfinite[i]);
  }
  p = idx.size(0);
  for (i = 0; i < p; i++) {
    yTemp[idx[i] - 1] = rtNaN;
  }
  //  determine the peaks and inflection points of the signal
  //  bookend Y by NaN and make index vector
  // --------------------------------------------------------------------------
  base.set_size(yTemp.size(0) + 2);
  base[0] = rtNaN;
  p = yTemp.size(0);
  for (i = 0; i < p; i++) {
    base[i + 1] = yTemp[i];
  }
  base[yTemp.size(0) + 1] = rtNaN;
  yTemp.set_size(base.size(0));
  p = base.size(0);
  for (i = 0; i < p; i++) {
    yTemp[i] = base[i];
  }
  //  keep only the first of any adjacent pairs of equal values (including NaN).
  yFinite.set_size(yTemp.size(0));
  p = yTemp.size(0);
  for (i = 0; i < p; i++) {
    yFinite[i] = std::isnan(yTemp[i]);
  }
  p = yFinite.size(0);
  for (i = 0; i < p; i++) {
    yFinite[i] = !yFinite[i];
  }
  if (yTemp.size(0) - 1 == yFinite.size(0) - 1) {
    p = yTemp.size(0) - 1;
    b_yTemp.set_size(yTemp.size(0) - 1);
    for (i = 0; i < p; i++) {
      b_yTemp[i] =
          ((yTemp[i] != yTemp[i + 1]) && (yFinite[i] || yFinite[i + 1]));
    }
    coder::eml_find(b_yTemp, idx);
  } else {
    d_binary_expand_op(idx, yTemp, yFinite);
  }
  sortIdx.set_size(idx.size(0) + 1);
  sortIdx[0] = 0;
  p = idx.size(0);
  for (i = 0; i < p; i++) {
    sortIdx[i + 1] = idx[i];
  }
  iTemp.set_size(sortIdx.size(0));
  p = sortIdx.size(0);
  for (i = 0; i < p; i++) {
    iTemp[i] = sortIdx[i] + 1U;
  }
  //  take the sign of the first sample derivative
  base.set_size(iTemp.size(0));
  p = iTemp.size(0);
  for (i = 0; i < p; i++) {
    base[i] = yTemp[static_cast<int>(iTemp[i]) - 1];
  }
  coder::diff(base, yTemp);
  nx = yTemp.size(0);
  for (k = 0; k < nx; k++) {
    c_x = yTemp[k];
    if (!std::isnan(yTemp[k])) {
      if (yTemp[k] < 0.0) {
        c_x = -1.0;
      } else {
        c_x = (yTemp[k] > 0.0);
      }
    }
    yTemp[k] = c_x;
  }
  //  find local maxima
  //  find all transitions from rising to falling or to NaN
  if (yTemp.size(0) - 1 < 1) {
    p = 0;
  } else {
    p = yTemp.size(0) - 1;
  }
  if (yTemp.size(0) < 2) {
    i = 0;
    q = 0;
  } else {
    i = 1;
    q = yTemp.size(0);
  }
  //  index into the original index vector without the NaN bookend.
  coder::diff(yTemp, base);
  b_yTemp.set_size(base.size(0));
  nx = base.size(0);
  for (j = 0; j < nx; j++) {
    b_yTemp[j] = (base[j] < 0.0);
  }
  coder::eml_find(b_yTemp, idx);
  iPk.set_size(idx.size(0));
  nx = idx.size(0);
  for (j = 0; j < nx; j++) {
    iPk[j] = static_cast<double>(iTemp[idx[j]]) - 1.0;
  }
  //  keep only the indices of finite peaks that meet the required
  //  minimum height and threshold
  b_iPk.set_size(iPk.size(0));
  nx = iPk.size(0);
  for (j = 0; j < nx; j++) {
    b_iPk[j] = iPk[j];
  }
  // --------------------------------------------------------------------------
  if (iPk.size(0) != 0) {
    nx = iPk.size(0) - 1;
    j = 0;
    pEnd = 0;
    for (b_i = 0; b_i <= nx; b_i++) {
      if (Yin[static_cast<int>(iPk[b_i]) - 1] > MinPeakHeight) {
        j++;
      }
      if (Yin[static_cast<int>(b_iPk[b_i]) - 1] > MinPeakHeight) {
        b_iPk[pEnd] = b_iPk[b_i];
        pEnd++;
      }
    }
    b_iPk.set_size(j);
  }
  // --------------------------------------------------------------------------
  base.set_size(b_iPk.size(0));
  nx = b_iPk.size(0);
  for (k = 0; k < nx; k++) {
    base[k] =
        std::fmax(Yin[static_cast<int>(b_iPk[k]) - 2],
                  Yin[static_cast<int>(static_cast<unsigned int>(b_iPk[k]))]);
  }
  if (b_iPk.size(0) == base.size(0)) {
    yFinite.set_size(b_iPk.size(0));
    nx = b_iPk.size(0);
    for (j = 0; j < nx; j++) {
      yFinite[j] = (Yin[static_cast<int>(b_iPk[j]) - 1] - base[j] >= 0.0);
    }
  } else {
    c_binary_expand_op(yFinite, Yin, b_iPk, base);
  }
  nx = yFinite.size(0) - 1;
  j = 0;
  pEnd = 0;
  for (b_i = 0; b_i <= nx; b_i++) {
    if (yFinite[b_i]) {
      j++;
      b_iPk[pEnd] = b_iPk[b_i];
      pEnd++;
    }
  }
  b_iPk.set_size(j);
  //  obtain the indices of each peak (iPk), the prominence base (bPk), and
  //  the x- and y- coordinates of the peak base (bxPk, byPk) and the width
  //  (wxPk)
  if (p == q - i) {
    b_yTemp.set_size(p);
    for (q = 0; q < p; q++) {
      b_yTemp[q] = (yTemp[q] != yTemp[i + q]);
    }
    coder::eml_find(b_yTemp, idx);
  } else {
    b_binary_expand_op(idx, yTemp, p - 1, i, q - 1);
  }
  base.set_size(idx.size(0));
  p = idx.size(0);
  for (i = 0; i < p; i++) {
    base[i] = static_cast<double>(iTemp[idx[i]]) - 1.0;
  }
  my_findExtents(Yin, b_x, b_iPk, iPk, iInfinite, base, MinPeakWidth, yTemp,
                 bxPk, byPk, wxPk);
  //  find the indices of the largest peaks within the specified distance
  //  Start with the larger peaks to make sure we don't accidentally keep a
  //  small peak and remove a large peak in its neighborhood.
  // --------------------------------------------------------------------------
  if ((b_iPk.size(0) == 0) || (MinPeakDistance == 0.0)) {
    int n;
    if (b_iPk.size(0) < 1) {
      n = 0;
    } else {
      n = b_iPk.size(0);
    }
    y.set_size(1, n);
    if (n > 0) {
      y[0] = 1;
      nx = 1;
      for (k = 2; k <= n; k++) {
        nx++;
        y[k - 1] = nx;
      }
    }
    idx.set_size(y.size(1));
    p = y.size(1);
    for (i = 0; i < p; i++) {
      idx[i] = y[i];
    }
  } else {
    double x_tmp;
    int n;
    //  copy peak values and locations to a temporary place
    //  Order peaks from large to small
    n = b_iPk.size(0) + 1;
    sortIdx.set_size(b_iPk.size(0));
    p = b_iPk.size(0);
    for (i = 0; i < p; i++) {
      sortIdx[i] = 0;
    }
    iwork.set_size(b_iPk.size(0));
    i = b_iPk.size(0) - 1;
    for (k = 1; k <= i; k += 2) {
      x_tmp = Yin[static_cast<int>(b_iPk[k - 1]) - 1];
      if ((x_tmp >= Yin[static_cast<int>(b_iPk[k]) - 1]) || std::isnan(x_tmp)) {
        sortIdx[k - 1] = k;
        sortIdx[k] = k + 1;
      } else {
        sortIdx[k - 1] = k + 1;
        sortIdx[k] = k;
      }
    }
    if ((b_iPk.size(0) & 1) != 0) {
      sortIdx[b_iPk.size(0) - 1] = b_iPk.size(0);
    }
    b_i = 2;
    while (b_i < n - 1) {
      nx = b_i << 1;
      j = 1;
      for (pEnd = b_i + 1; pEnd < n; pEnd = qEnd + b_i) {
        int kEnd;
        p = j - 1;
        q = pEnd;
        qEnd = j + nx;
        if (qEnd > n) {
          qEnd = n;
        }
        k = 0;
        kEnd = qEnd - j;
        while (k + 1 <= kEnd) {
          x_tmp = Yin[static_cast<int>(b_iPk[sortIdx[p] - 1]) - 1];
          i = sortIdx[q - 1];
          if ((x_tmp >= Yin[static_cast<int>(b_iPk[i - 1]) - 1]) ||
              std::isnan(x_tmp)) {
            iwork[k] = sortIdx[p];
            p++;
            if (p + 1 == pEnd) {
              while (q < qEnd) {
                k++;
                iwork[k] = sortIdx[q - 1];
                q++;
              }
            }
          } else {
            iwork[k] = i;
            q++;
            if (q == qEnd) {
              while (p + 1 < pEnd) {
                k++;
                iwork[k] = sortIdx[p];
                p++;
              }
            }
          }
          k++;
        }
        for (k = 0; k < kEnd; k++) {
          sortIdx[(j + k) - 1] = iwork[k];
        }
        j = qEnd;
      }
      b_i = nx;
    }
    base.set_size(sortIdx.size(0));
    p = sortIdx.size(0);
    for (i = 0; i < p; i++) {
      base[i] = b_x[static_cast<int>(b_iPk[sortIdx[i] - 1]) - 1];
    }
    yFinite.set_size(sortIdx.size(0));
    p = sortIdx.size(0);
    for (i = 0; i < p; i++) {
      yFinite[i] = false;
    }
    i = sortIdx.size(0);
    for (b_i = 0; b_i < i; b_i++) {
      if (!yFinite[b_i]) {
        //  If the peak is not in the neighborhood of a larger peak, find
        //  secondary peaks to eliminate.
        if (yFinite.size(0) == base.size(0)) {
          x_tmp = b_x[static_cast<int>(b_iPk[sortIdx[b_i] - 1]) - 1];
          c_x = x_tmp - MinPeakDistance;
          x_tmp += MinPeakDistance;
          p = yFinite.size(0);
          for (q = 0; q < p; q++) {
            yFinite[q] =
                (yFinite[q] || ((base[q] >= c_x) && (base[q] <= x_tmp)));
          }
        } else {
          binary_expand_op(yFinite, base, b_x, b_iPk, sortIdx, b_i,
                           MinPeakDistance);
        }
        yFinite[b_i] = false;
        //  Keep current peak
      }
    }
    //  report back indices in consecutive order
    nx = yFinite.size(0) - 1;
    j = 0;
    for (b_i = 0; b_i <= nx; b_i++) {
      if (!yFinite[b_i]) {
        j++;
      }
    }
    r.set_size(j);
    pEnd = 0;
    for (b_i = 0; b_i <= nx; b_i++) {
      if (!yFinite[b_i]) {
        r[pEnd] = b_i + 1;
        pEnd++;
      }
    }
    idx.set_size(r.size(0));
    p = r.size(0);
    for (i = 0; i < p; i++) {
      idx[i] = sortIdx[r[i] - 1];
    }
    coder::internal::sort(idx);
  }
  //  re-order and bound the number of peaks based upon the index vector
  // --------------------------------------------------------------------------
  if (idx.size(0) > Yin.size(0)) {
    if (Yin.size(0) < 1) {
      i = 0;
    } else {
      i = Yin.size(0);
    }
    idx.set_size(i);
  }
  //  use the index vector to fetch the correct peaks.
  // --------------------------------------------------------------------------
  //  assign output variables
  // coder.internal.prefer_const(yIsRow,xIsRow);
  // --------------------------------------------------------------------------
  //  fetch the coordinates of the peak
  Xpk.set_size(idx.size(0));
  p = idx.size(0);
  for (i = 0; i < p; i++) {
    Xpk[i] = b_x[static_cast<int>(b_iPk[idx[i] - 1]) - 1];
  }
  //  compute the width and prominence
  //  preserve orientation of Y (and P)
  //  preserve orientation of X (and W)
}

//
// File trailer for M_FP.cpp
//
// [EOF]
//

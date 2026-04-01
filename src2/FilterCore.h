#pragma once
#ifndef _FILTERCORE_H_
#define _FILTERCORE_H_
#include"common.h"
#pragma region һά�����˲�
// =============================================================================
void inline NormalizeBA(double* &b, double* &a, int AParam,int BParam)
{
    // Normalize filter parameters such that a[0] is 1.0.
    double a0 = a[0];
    int i = 0, j = 0, f = AParam,f1= BParam;
    while (i < f1) {
        b[i++] /= a0;
    }
    while ( j < f) {
        a[j++] /= a0;
    }
    return;
}
void inline CoreDoubleN(double* X, int MX, int NX, double* a, double* b,
    int order, double* Z, double* Y)
{
 
    double Xi, Yi;
    int i, j, R;

    i = 0;
    while (NX--) {                         // Next slice
        R = i + MX;                         // End of the column
        while (i < R) {
            Xi = X[i];                       // Get signal
            Yi = b[0] * Xi + Z[0];           // Filtered value
            for (j = 1; j < order; j++) {    // Update conditions
                Z[j - 1] = b[j] * Xi + Z[j] - a[j] * Yi;
            }
            Z[order - 1] = b[order] * Xi - a[order] * Yi;

            Y[i++] = Yi;                      // Write to output
        }
        Z += order;                          // Next condition vector
    }

    return;
}

// =============================================================================
void inline CoreDouble2(double* X, int MX, int NX, double* a, double* b,
    double* Z, double* Y)
{

    double Xi, Yi, z0, a1 = a[1];
    int i = 0, C;

    while (NX--) {
        z0 = Z[0];
        C = i + MX;
        while (i < C) {
            Xi = X[i];
            Yi = b[0] * Xi + z0;
            z0 = b[1] * Xi - a1 * Yi;
            Y[i++] = Yi;
        }
        *Z++ = z0;
    }

    return;
}

// =============================================================================
void inline CoreDouble3(double* X, int MX, int NX, double* a, double* b,
    double* Z, double* Y)
{
    double Xi, Yi, z0, z1, a1 = a[1], a2 = a[2];
    int i = 0, C;

    while (NX--) {
        z0 = Z[0];
        z1 = Z[1];
        C = i + MX;
        while (i < C) {
            Xi = X[i];
            Yi = b[0] * Xi + z0;
            z0 = b[1] * Xi + z1 - a1 * Yi;
            z1 = b[2] * Xi - a2 * Yi;
            Y[i++] = Yi;
        }
        *Z++ = z0;
        *Z++ = z1;
    }

    return;
}

// =============================================================================
void inline CoreDouble4(double* X, int MX, int NX, double* a, double* b,
    double* Z, double* Y)
{
    double Xi, Yi, z0, z1, z2, a1 = a[1], a2 = a[2], a3 = a[3];
    int i = 0, C;

    while (NX--) {
        z0 = Z[0];
        z1 = Z[1];
        z2 = Z[2];
        C = i + MX;
        while (i < C) {
            Xi = X[i];
            Yi = b[0] * Xi + z0;
            z0 = b[1] * Xi + z1 - a1 * Yi;
            z1 = b[2] * Xi + z2 - a2 * Yi;
            z2 = b[3] * Xi - a3 * Yi;
            Y[i++] = Yi;
        }
        *Z++ = z0;
        *Z++ = z1;
        *Z++ = z2;
    }

    return;
}

// =============================================================================
void inline CoreDouble5(double* X, int MX, int NX, double* a, double* b,
    double* Z, double* Y)
{
    double Xi, Yi, z0, z1, z2, z3, a1 = a[1], a2 = a[2], a3 = a[3], a4 = a[4];
    int i = 0, C;

    while (NX--) {
        z0 = Z[0];
        z1 = Z[1];
        z2 = Z[2];
        z3 = Z[3];
        C = i + MX;
        while (i < C) {
            Xi = X[i];
            Yi = b[0] * Xi + z0;
            z0 = b[1] * Xi + z1 - a1 * Yi;
            z1 = b[2] * Xi + z2 - a2 * Yi;
            z2 = b[3] * Xi + z3 - a3 * Yi;
            z3 = b[4] * Xi - a4 * Yi;
            Y[i++] = Yi;
        }
        *Z++ = z0;
        *Z++ = z1;
        *Z++ = z2;
        *Z++ = z3;
    }

    return;
}

// =============================================================================
void inline CoreDouble6(double* X, int MX, int NX, double* a, double* b,
    double* Z, double* Y)
{
    double Xi, Yi, z0, z1, z2, z3, z4,
        a1 = a[1], a2 = a[2], a3 = a[3], a4 = a[4], a5 = a[5];
    int i = 0, C;

    while (NX--) {
        z0 = Z[0];
        z1 = Z[1];
        z2 = Z[2];
        z3 = Z[3];
        z4 = Z[4];
        C = i + MX;
        while (i < C) {
            Xi = X[i];
            Yi = b[0] * Xi + z0;
            z0 = b[1] * Xi + z1 - a1 * Yi;
            z1 = b[2] * Xi + z2 - a2 * Yi;
            z2 = b[3] * Xi + z3 - a3 * Yi;
            z3 = b[4] * Xi + z4 - a4 * Yi;
            z4 = b[5] * Xi - a5 * Yi;
            Y[i++] = Yi;
        }
        *Z++ = z0;
        *Z++ = z1;
        *Z++ = z2;
        *Z++ = z3;
        *Z++ = z4;
    }

    return;
}

// =============================================================================
void inline CoreDouble7(double* X, int MX, int NX, double* a, double* b,
    double* Z, double* Y)
{
    // Still 33% faster than the loop method.
    double Xi, Yi, z0, z1, z2, z3, z4, z5,
        a1 = a[1], a2 = a[2], a3 = a[3], a4 = a[4], a5 = a[5], a6 = a[6];
    int i = 0, C;

    while (NX--) {
        z0 = Z[0];
        z1 = Z[1];
        z2 = Z[2];
        z3 = Z[3];
        z4 = Z[4];
        z5 = Z[5];
        C = i + MX;
        while (i < C) {
            Xi = X[i];
            Yi = b[0] * Xi + z0;
            z0 = b[1] * Xi + z1 - a1 * Yi;
            z1 = b[2] * Xi + z2 - a2 * Yi;
            z2 = b[3] * Xi + z3 - a3 * Yi;
            z3 = b[4] * Xi + z4 - a4 * Yi;
            z4 = b[5] * Xi + z5 - a5 * Yi;
            z5 = b[6] * Xi - a6 * Yi;
            Y[i++] = Yi;
        }
        *Z++ = z0;
        *Z++ = z1;
        *Z++ = z2;
        *Z++ = z3;
        *Z++ = z4;
        *Z++ = z5;
    }

    return;
}

// *****************************************************************************
// ***                             DOUBLE REVERSE                            ***
// *****************************************************************************

void inline CoreDoubleNR(double* X, int MX, int NX, double* a, double* b,
    int order, double* Z, double* Y)
{
    // Method for general filter length.
    // Signal X is process backwards, but a, b, and  Z have standard direction.

    double Xi, Yi;
    int i, j, R;

    R = 0;
    while (NX--) {
        i = R + MX - 1;
        while (i >= R) {
            Xi = X[i];
            Yi = b[0] * Xi + Z[0];
            for (j = 1; j < order; j++) {
                Z[j - 1] = b[j] * Xi + Z[j] - a[j] * Yi;
            }
            Z[order - 1] = b[order] * Xi - a[order] * Yi;

            Y[i--] = Yi;
        }
        Z += order;
        R += MX;
    }

    return;
}

#pragma endregion
#endif

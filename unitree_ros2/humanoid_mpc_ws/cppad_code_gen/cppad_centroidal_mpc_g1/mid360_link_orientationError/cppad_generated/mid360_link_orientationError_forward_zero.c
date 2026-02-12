#include <math.h>
#include <stdio.h>

typedef struct Array {
    void* data;
    unsigned long size;
    int sparse;
    const unsigned long* idx;
    unsigned long nnz;
} Array;

struct LangCAtomicFun {
    void* libModel;
    int (*forward)(void* libModel,
                   int atomicIndex,
                   int q,
                   int p,
                   const Array tx[],
                   Array* ty);
    int (*reverse)(void* libModel,
                   int atomicIndex,
                   int p,
                   const Array tx[],
                   Array* px,
                   const Array py[]);
};

void mid360_link_orientationError_forward_zero(double const *const * in,
                                               double*const * out,
                                               struct LangCAtomicFun atomicFun) {
   //independent variables
   const double* x = in[0];

   //dependent variables
   double* y = out[0];

   // auxiliary variables
   double v[25];

   v[0] = sin(x[10]);
   v[1] = 0 - v[0];
   v[2] = cos(x[24]);
   v[3] = cos(x[10]);
   v[4] = sin(x[11]);
   v[5] = v[3] * v[4];
   v[6] = sin(x[24]);
   v[7] = v[1] * v[2] + v[5] * v[6];
   v[8] = cos(x[26]);
   v[9] = 0 - v[6];
   v[5] = v[1] * v[9] + v[5] * v[2];
   v[1] = sin(x[25]);
   v[10] = 0 - v[1];
   v[11] = cos(x[11]);
   v[12] = v[3] * v[11];
   v[13] = cos(x[25]);
   v[14] = v[5] * v[10] + v[12] * v[13];
   v[15] = sin(x[26]);
   v[16] = 0 - v[15];
   v[17] = v[7] * v[8] + v[14] * v[16];
   v[14] = v[7] * v[15] + v[14] * v[8];
   v[7] = 0.0401317925325597 * v[17] + 0.999194395114446 * v[14];
   v[18] = cos(x[9]);
   v[19] = v[18] * v[3];
   v[20] = v[18] * v[0];
   v[21] = sin(x[9]);
   v[22] = v[20] * v[4] - v[21] * v[11];
   v[23] = v[19] * v[2] + v[22] * v[6];
   v[22] = v[19] * v[9] + v[22] * v[2];
   v[20] = v[20] * v[11] + v[21] * v[4];
   v[19] = v[22] * v[10] + v[20] * v[13];
   v[24] = v[23] * v[8] + v[19] * v[16];
   v[19] = v[23] * v[15] + v[19] * v[8];
   v[23] = 0.999194395114446 * v[24] + -0.0401317925325597 * v[19];
   v[3] = v[21] * v[3];
   v[21] = v[21] * v[0];
   v[0] = v[21] * v[4] + v[18] * v[11];
   v[9] = v[3] * v[9] + v[0] * v[2];
   v[21] = v[21] * v[11] - v[18] * v[4];
   v[18] = v[9] * v[13] + v[21] * v[1];
   v[12] = v[5] * v[13] + v[12] * v[1];
   v[0] = v[3] * v[2] + v[0] * v[6];
   v[21] = v[9] * v[10] + v[21] * v[13];
   v[16] = v[0] * v[8] + v[21] * v[16];
   v[21] = v[0] * v[15] + v[21] * v[8];
   v[0] = 0.0401317925325597 * v[16] + 0.999194395114446 * v[21];
   v[15] = v[12] - v[0];
   v[19] = 0.0401317925325597 * v[24] + 0.999194395114446 * v[19];
   v[14] = 0.999194395114446 * v[17] + -0.0401317925325597 * v[14];
   v[17] = v[19] - v[14];
   if( v[23] > v[18] ) {
      v[24] = v[15];
   } else {
      v[24] = v[17];
   }
   v[8] = 0 - v[18];
   v[21] = 0.999194395114446 * v[16] + -0.0401317925325597 * v[21];
   v[20] = v[22] * v[13] + v[20] * v[1];
   v[22] = v[21] - v[20];
   if( v[23] > v[18] ) {
      v[13] = 1 + v[23] - v[18] - v[7];
   } else {
      v[13] = 1 + v[18] - v[23] - v[7];
   }
   if( v[23] < 0 - v[18] ) {
      v[1] = 1 + v[7] - v[23] - v[18];
   } else {
      v[1] = 1 + v[23] + v[18] + v[7];
   }
   if( v[7] < 0 ) {
      v[1] = v[13];
   } else {
      v[1] = v[1];
   }
   if( v[23] < v[8] ) {
      v[13] = v[22];
   } else {
      v[13] = v[1];
   }
   if( v[7] < 0 ) {
      v[13] = v[24];
   } else {
      v[13] = v[13];
   }
   v[24] = 0.5 / sqrt(v[1]);
   v[13] = v[13] * v[24];
   v[20] = v[21] + v[20];
   if( v[23] > v[18] ) {
      v[21] = v[20];
   } else {
      v[21] = v[1];
   }
   v[0] = v[12] + v[0];
   if( v[23] < 0 - v[18] ) {
      v[17] = v[0];
   } else {
      v[17] = v[17];
   }
   if( v[7] < 0 ) {
      v[17] = v[21];
   } else {
      v[17] = v[17];
   }
   v[17] = v[17] * v[24];
   if( v[23] > v[18] ) {
      v[20] = v[1];
   } else {
      v[20] = v[20];
   }
   v[14] = v[19] + v[14];
   if( v[23] < v[8] ) {
      v[15] = v[14];
   } else {
      v[15] = v[15];
   }
   if( v[7] < 0 ) {
      v[15] = v[20];
   } else {
      v[15] = v[15];
   }
   v[15] = v[15] * v[24];
   if( v[23] > v[18] ) {
      v[14] = v[14];
   } else {
      v[14] = v[0];
   }
   if( v[23] < v[8] ) {
      v[1] = v[1];
   } else {
      v[1] = v[22];
   }
   if( v[7] < 0 ) {
      v[1] = v[14];
   } else {
      v[1] = v[1];
   }
   v[1] = v[1] * v[24];
   y[0] = v[13] * x[35] + v[17] * x[37] - x[38] * v[15] - v[1] * x[36];
   y[1] = v[13] * x[36] + v[1] * x[35] - x[38] * v[17] - v[15] * x[37];
   y[2] = v[13] * x[37] + v[15] * x[36] - x[38] * v[1] - v[17] * x[35];
}


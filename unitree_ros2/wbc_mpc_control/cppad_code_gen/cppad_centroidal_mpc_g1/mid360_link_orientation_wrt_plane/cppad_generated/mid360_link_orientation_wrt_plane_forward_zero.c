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

void mid360_link_orientation_wrt_plane_forward_zero(double const *const * in,
                                                    double*const * out,
                                                    struct LangCAtomicFun atomicFun) {
   //independent variables
   const double* x = in[0];

   //dependent variables
   double* y = out[0];

   // auxiliary variables
   double v[18];

   v[0] = sin(x[9]);
   v[1] = cos(x[10]);
   v[2] = v[0] * v[1];
   v[3] = cos(x[24]);
   v[4] = sin(x[10]);
   v[5] = v[0] * v[4];
   v[6] = sin(x[11]);
   v[7] = cos(x[9]);
   v[8] = cos(x[11]);
   v[9] = v[5] * v[6] + v[7] * v[8];
   v[10] = sin(x[24]);
   v[11] = v[2] * v[3] + v[9] * v[10];
   v[12] = cos(x[26]);
   v[13] = 0 - v[10];
   v[14] = 0 - sin(x[25]);
   v[15] = cos(x[25]);
   v[9] = (v[2] * v[13] + v[9] * v[3]) * v[14] + (v[5] * v[8] - v[7] * v[6]) * v[15];
   v[5] = sin(x[26]);
   v[2] = 0 - v[5];
   v[9] = 0.0401317925325597 * (v[11] * v[12] + v[9] * v[2]) + 0.999194395114446 * (v[11] * v[5] + v[9] * v[12]);
   v[11] = 0 - v[4];
   v[16] = v[1] * v[6];
   v[17] = v[11] * v[3] + v[16] * v[10];
   v[16] = (v[11] * v[13] + v[16] * v[3]) * v[14] + v[1] * v[8] * v[15];
   v[16] = 0.0401317925325597 * (v[17] * v[12] + v[16] * v[2]) + 0.999194395114446 * (v[17] * v[5] + v[16] * v[12]);
   v[17] = v[9] * x[37] - v[16] * x[36];
   v[1] = v[7] * v[1];
   v[7] = v[7] * v[4];
   v[4] = v[7] * v[6] - v[0] * v[8];
   v[10] = v[1] * v[3] + v[4] * v[10];
   v[4] = (v[1] * v[13] + v[4] * v[3]) * v[14] + (v[7] * v[8] + v[0] * v[6]) * v[15];
   v[4] = 0.0401317925325597 * (v[10] * v[12] + v[4] * v[2]) + 0.999194395114446 * (v[10] * v[5] + v[4] * v[12]);
   v[10] = v[16] * x[35] - v[4] * x[37];
   v[2] = v[4] * x[36] - v[9] * x[35];
   v[4] = 1 + v[4] * x[35] + v[9] * x[36] + v[16] * x[37];
   v[4] = sqrt(v[10] * v[10] + v[17] * v[17] + v[2] * v[2] + v[4] * v[4]);
   y[0] = 0 - v[17] / v[4];
   y[1] = 0 - v[10] / v[4];
   y[2] = 0 - v[2] / v[4];
}


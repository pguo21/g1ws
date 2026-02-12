void mid360_link_KinematicsQuadraticCost_info(const char** baseName,
                                              unsigned long* m,
                                              unsigned long* n,
                                              unsigned int* indCount,
                                              unsigned int* depCount) {
   *baseName = "double  d";
   *m = 12;
   *n = 96;
   *depCount = 1; // number of dependent array variables
   *indCount = 1; // number of independent array variables
}


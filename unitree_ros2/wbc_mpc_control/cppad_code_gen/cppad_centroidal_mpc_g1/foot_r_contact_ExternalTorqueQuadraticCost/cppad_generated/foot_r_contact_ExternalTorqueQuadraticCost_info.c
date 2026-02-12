void foot_r_contact_ExternalTorqueQuadraticCost_info(const char** baseName,
                                                     unsigned long* m,
                                                     unsigned long* n,
                                                     unsigned int* indCount,
                                                     unsigned int* depCount) {
   *baseName = "double  d";
   *m = 6;
   *n = 78;
   *depCount = 1; // number of dependent array variables
   *indCount = 1; // number of independent array variables
}


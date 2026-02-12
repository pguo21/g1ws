void foot_l_contact_contact_moment_XY_constraint_jacobian_sparsity(unsigned long const** row,
                                                                   unsigned long const** col,
                                                                   unsigned long* nnz) {
   static unsigned long const rows[60] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3};
   static unsigned long const cols[60] = {10,11,12,13,14,15,16,17,18,36,37,38,39,40,41,10,11,12,13,14,15,16,17,18,36,37,38,39,40,41,10,11,12,13,14,15,16,17,18,36,37,38,39,40,41,10,11,12,13,14,15,16,17,18,36,37,38,39,40,41};
   *row = rows;
   *col = cols;
   *nnz = 60;
}

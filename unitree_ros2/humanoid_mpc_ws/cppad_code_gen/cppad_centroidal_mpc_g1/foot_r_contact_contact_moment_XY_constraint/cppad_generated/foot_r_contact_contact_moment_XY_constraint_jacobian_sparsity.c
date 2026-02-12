void foot_r_contact_contact_moment_XY_constraint_jacobian_sparsity(unsigned long const** row,
                                                                   unsigned long const** col,
                                                                   unsigned long* nnz) {
   static unsigned long const rows[60] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3};
   static unsigned long const cols[60] = {10,11,12,19,20,21,22,23,24,42,43,44,45,46,47,10,11,12,19,20,21,22,23,24,42,43,44,45,46,47,10,11,12,19,20,21,22,23,24,42,43,44,45,46,47,10,11,12,19,20,21,22,23,24,42,43,44,45,46,47};
   *row = rows;
   *col = cols;
   *nnz = 60;
}

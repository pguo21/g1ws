void foot_r_contact_position_jacobian_sparsity(unsigned long const** row,
                                               unsigned long const** col,
                                               unsigned long* nnz) {
   static unsigned long const rows[29] = {0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,2,2,2,2,2,2,2,2,2};
   static unsigned long const cols[29] = {6,9,10,11,18,19,20,21,22,23,7,9,10,11,18,19,20,21,22,23,8,10,11,18,19,20,21,22,23};
   *row = rows;
   *col = cols;
   *nnz = 29;
}

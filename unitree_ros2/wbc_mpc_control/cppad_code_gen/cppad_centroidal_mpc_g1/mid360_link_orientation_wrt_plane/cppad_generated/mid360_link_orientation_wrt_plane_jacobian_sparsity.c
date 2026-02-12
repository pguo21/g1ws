void mid360_link_orientation_wrt_plane_jacobian_sparsity(unsigned long const** row,
                                                         unsigned long const** col,
                                                         unsigned long* nnz) {
   static unsigned long const rows[18] = {0,0,0,0,0,0,1,1,1,1,1,1,2,2,2,2,2,2};
   static unsigned long const cols[18] = {9,10,11,24,25,26,9,10,11,24,25,26,9,10,11,24,25,26};
   *row = rows;
   *col = cols;
   *nnz = 18;
}

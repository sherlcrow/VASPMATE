#include <tools.h>

#include "test_framework.h"

TEST(IsNum_accepts_digit_strings_and_rejects_others) {
  EXPECT_TRUE(IsNum("12345"));
  EXPECT_TRUE(IsNum("0"));
  EXPECT_FALSE(IsNum("12a"));
  EXPECT_FALSE(IsNum("-1"));
  EXPECT_FALSE(IsNum("1.0"));
  EXPECT_TRUE(IsNum(""));
}

TEST(AddVec_adds_elementwise_and_rejects_size_mismatch) {
  vector<double> a{1.0, 2.0, 3.0};
  vector<double> b{0.5, -2.0, 10.0};
  vector<double> sum = AddVec(a, b);
  EXPECT_EQ((size_t)3, sum.size());
  EXPECT_NEAR(1.5, sum[0], 1e-12);
  EXPECT_NEAR(0.0, sum[1], 1e-12);
  EXPECT_NEAR(13.0, sum[2], 1e-12);

  vector<double> shorter{1.0};
  EXPECT_TRUE(AddVec(a, shorter).empty());
}

TEST(vector_operators_add_subtract_and_multiply) {
  vector<double> a{1.0, 2.0, 4.0};
  vector<double> b{2.0, 3.0, 0.5};

  vector<double> shifted = a - 1.0;
  EXPECT_NEAR(0.0, shifted[0], 1e-12);
  EXPECT_NEAR(3.0, shifted[2], 1e-12);

  vector<double> added = a + b;
  EXPECT_NEAR(3.0, added[0], 1e-12);
  EXPECT_NEAR(4.5, added[2], 1e-12);

  vector<double> product = a * b;
  EXPECT_NEAR(2.0, product[0], 1e-12);
  EXPECT_NEAR(2.0, product[2], 1e-12);

  vector<double> mismatched{1.0};
  EXPECT_TRUE((a + mismatched).empty());
  EXPECT_TRUE((a * mismatched).empty());
}

TEST(Intergral_computes_cumulative_trapezoid) {
  vector<double> x{0.0, 1.0, 2.0, 3.0};
  vector<double> y{0.0, 2.0, 4.0, 6.0};
  vector<double> integral = Intergral(x, y);
  EXPECT_EQ((size_t)4, integral.size());
  EXPECT_NEAR(0.0, integral[0], 1e-12);
  EXPECT_NEAR(1.0, integral[1], 1e-12);
  EXPECT_NEAR(4.0, integral[2], 1e-12);
  EXPECT_NEAR(9.0, integral[3], 1e-12);

  vector<double> mismatched{0.0};
  EXPECT_TRUE(Intergral(x, mismatched).empty());
}

TEST(SumVec_sums_all_elements) {
  EXPECT_NEAR(0.0, SumVec(vector<double>()), 1e-12);
  EXPECT_NEAR(2.5, SumVec(vector<double>{1.0, -1.0, 2.5}), 1e-12);
}

TEST(volume_returns_absolute_cell_volume) {
  double cubic[3][3] = {{2, 0, 0}, {0, 3, 0}, {0, 0, 4}};
  EXPECT_NEAR(24.0, volume(cubic), 1e-10);

  double flipped[3][3] = {{0, 3, 0}, {2, 0, 0}, {0, 0, 4}};
  EXPECT_NEAR(24.0, volume(flipped), 1e-10);

  double degenerate[3][3] = {{1, 0, 0}, {2, 0, 0}, {0, 0, 1}};
  EXPECT_NEAR(0.0, volume(degenerate), 1e-10);
}

TEST(RecMat_builds_reciprocal_lattice_of_orthorhombic_cell) {
  double cell[3][3] = {{2, 0, 0}, {0, 4, 0}, {0, 0, 5}};
  double rec[3][3];
  RecMat(cell, rec);
  EXPECT_NEAR(2 * Pi / 2.0, rec[0][0], 1e-10);
  EXPECT_NEAR(2 * Pi / 4.0, rec[1][1], 1e-10);
  EXPECT_NEAR(2 * Pi / 5.0, rec[2][2], 1e-10);
  EXPECT_NEAR(0.0, rec[0][1], 1e-10);
  EXPECT_NEAR(0.0, rec[2][0], 1e-10);
}

TEST(copy_vec3d_copies_every_element) {
  double src[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  double dst[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
  copy_vec3d(src, dst);
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j) EXPECT_NEAR(src[i][j], dst[i][j], 1e-12);
}

TEST(multi_mat_multiplies_matrices) {
  double a[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  double identity[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
  double out[3][3];
  multi_mat(a, identity, out);
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j) EXPECT_NEAR(a[i][j], out[i][j], 1e-12);

  double b[3][3] = {{0, 1, 0}, {0, 0, 1}, {1, 0, 0}};
  multi_mat(a, b, out);
  EXPECT_NEAR(3.0, out[0][0], 1e-12);
  EXPECT_NEAR(1.0, out[0][1], 1e-12);
  EXPECT_NEAR(2.0, out[0][2], 1e-12);
}

TEST(Isequal_compares_within_tolerance) {
  EXPECT_TRUE(Isequal(1.0, 1.0 + 1e-6, 1e-5));
  EXPECT_FALSE(Isequal(1.0, 1.1, 1e-5));
  EXPECT_TRUE(Isequal(-2.0, -2.0, 0.0));
}

TEST(ExtractNumbersFromString_parses_integers_in_order) {
  char buf[] = "K 12 x 340 y";
  vector<int> nums = ExtractNumbersFromString(buf, (int)strlen(buf));
  EXPECT_EQ((size_t)strlen(buf), nums.size());
  EXPECT_EQ(12, nums[0]);
  EXPECT_EQ(340, nums[1]);
  EXPECT_EQ(0, nums[2]);
}

TEST(maxvalue_and_minvalue_on_flat_vector) {
  vector<double> v{3.0, -1.0, 7.5, 0.0};
  EXPECT_NEAR(7.5, maxvalue(v), 1e-12);
  EXPECT_NEAR(-1.0, minvalue(v), 1e-12);
}

TEST(maxvalue_and_minvalue_on_nested_vector) {
  vector<vector<double> > v{{1.0, 2.0}, {-4.0, 3.5}};
  EXPECT_NEAR(3.5, maxvalue(v), 1e-12);
  EXPECT_NEAR(-4.0, minvalue(v), 1e-12);
}

TEST(zdgys_returns_greatest_common_divisor) {
  EXPECT_EQ(6, zdgys(12, 18));
  EXPECT_EQ(1, zdgys(7, 13));
  EXPECT_EQ(5, zdgys(5, 5));
}

TEST(TranDecimalTofraction_reduces_fraction) {
  EXPECT_EQ(std::string("1/2"), TranDecimalTofraction("0.5"));
  EXPECT_EQ(std::string("1/4"), TranDecimalTofraction("0.25"));
  EXPECT_EQ(std::string("3/2"), TranDecimalTofraction("1.5"));
}

TEST(RemovePostfixNum_strips_trailing_digits_of_species_label) {
  EXPECT_EQ(std::string("Fe"), RemovePostfixNum("Fe1"));
  EXPECT_EQ(std::string("O"), RemovePostfixNum("O23"));
  EXPECT_EQ(std::string("Mn"), RemovePostfixNum("Mn"));
  EXPECT_EQ(std::string(""), RemovePostfixNum("12"));
}

TEST(midToBack_and_getValue_evaluate_expressions) {
  EXPECT_NEAR(14.0, getValue(midToBack("2+3*4")), 1e-12);
  EXPECT_NEAR(20.0, getValue(midToBack("(2+3)*4")), 1e-12);
  EXPECT_NEAR(2.5, getValue(midToBack("10/4")), 1e-12);
  EXPECT_NEAR(8.0, getValue(midToBack("2^3")), 1e-12);
  EXPECT_NEAR(1.0, getValue(midToBack("10%3")), 1e-12);
  EXPECT_NEAR(-1.0, getValue(midToBack("-3+2")), 1e-12);
  EXPECT_NEAR(0.0, getValue(midToBack("")), 1e-12);
}

TEST(IsSameVector_compares_with_tolerance) {
  vector<double> a{1.0, 2.0};
  vector<double> b{1.0, 2.00001};
  vector<double> c{1.0, 2.1};
  vector<double> d{1.0};
  EXPECT_TRUE(IsSameVector(a, b));
  EXPECT_FALSE(IsSameVector(a, c));
  EXPECT_FALSE(IsSameVector(a, d));
}

TEST(len_counts_whitespace_separated_fields_of_first_line) {
  char one[] = "  Fe O  H \n more";
  EXPECT_EQ(3, len(one));
  char empty[] = "\n";
  EXPECT_EQ(0, len(empty));
  char tabs[] = "\t1\t2\t";
  EXPECT_EQ(2, len(tabs));
}

TEST(getlength_returns_norm_of_each_lattice_vector) {
  double cell[3][3] = {{3, 4, 0}, {0, 5, 0}, {0, 0, 2}};
  double length[3];
  getlength(cell, length);
  EXPECT_NEAR(5.0, length[0], 1e-12);
  EXPECT_NEAR(5.0, length[1], 1e-12);
  EXPECT_NEAR(2.0, length[2], 1e-12);
}

TEST(brinv_inverts_matrix) {
  double cell[3][3] = {{2, 0, 0}, {0, 4, 0}, {0, 0, 5}};
  double inv[3][3];
  brinv(cell, inv);
  double product[3][3];
  multi_mat(cell, inv, product);
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j) EXPECT_NEAR(i == j ? 1.0 : 0.0, product[i][j], 1e-10);
}

TEST(transpose_matrix_fills_preallocated_output) {
  vector<vector<double> > v{{1.0, 2.0, 3.0}, {4.0, 5.0, 6.0}};
  vector<vector<double> > t(3, vector<double>(2, 0.0));
  transpose_matrix(v, t);
  EXPECT_NEAR(1.0, t[0][0], 1e-12);
  EXPECT_NEAR(4.0, t[0][1], 1e-12);
  EXPECT_NEAR(3.0, t[2][0], 1e-12);
  EXPECT_NEAR(6.0, t[2][1], 1e-12);
}

TEST(mutil_multiplies_dynamic_matrices) {
  vector<vector<double> > m1{{1.0, 2.0}, {3.0, 4.0}};
  vector<vector<double> > m2{{0.0, 1.0}, {1.0, 0.0}};
  vector<vector<double> > product = mutil(m1, m2);
  EXPECT_EQ((size_t)2, product.size());
  EXPECT_NEAR(2.0, product[0][0], 1e-12);
  EXPECT_NEAR(1.0, product[0][1], 1e-12);
  EXPECT_NEAR(4.0, product[1][0], 1e-12);
  EXPECT_NEAR(3.0, product[1][1], 1e-12);
}

TEST(cross_computes_cross_product) {
  double a[3] = {1, 0, 0};
  double b[3] = {0, 1, 0};
  double c[3];
  cross(a, b, c);
  EXPECT_NEAR(0.0, c[0], 1e-12);
  EXPECT_NEAR(0.0, c[1], 1e-12);
  EXPECT_NEAR(1.0, c[2], 1e-12);

  cross(b, a, c);
  EXPECT_NEAR(-1.0, c[2], 1e-12);
}

TEST(ITP_french_rejects_inconsistent_grid_and_scales_grid) {
  int init_size[3] = {2, 2, 2};
  int out_size[3] = {0, 0, 0};
  vector<double> bad_pot(3, 1.0);
  vector<double> out;
  ITP_french(init_size, bad_pot, out_size, out, 2);
  EXPECT_TRUE(out.empty());
  EXPECT_EQ(0, out_size[0]);

  vector<double> pot(8, 1.0);
  ITP_french(init_size, pot, out_size, out, 2);
  EXPECT_EQ(4, out_size[0]);
  EXPECT_EQ(4, out_size[1]);
  EXPECT_EQ(4, out_size[2]);
  EXPECT_EQ((size_t)64, out.size());
  // Interpolating a constant field must reproduce that constant everywhere.
  for (size_t i = 0; i < out.size(); ++i) EXPECT_NEAR(1.0, out[i], 1e-8);
}

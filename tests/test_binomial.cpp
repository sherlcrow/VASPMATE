#include <Binomial.h>

#include "test_framework.h"

TEST(sum_adds_first_n_elements) {
  vector<double> v{1.0, 2.0, 3.0, 4.0};
  EXPECT_NEAR(0.0, sum(v, 0), 1e-12);
  EXPECT_NEAR(6.0, sum(v, 3), 1e-12);
  EXPECT_NEAR(10.0, sum(v, 4), 1e-12);
}

TEST(MutilSum_computes_dot_product) {
  vector<double> x{1.0, 2.0, 3.0};
  vector<double> y{4.0, 5.0, 6.0};
  EXPECT_NEAR(32.0, MutilSum(x, y, 3), 1e-12);
  EXPECT_NEAR(14.0, MutilSum(x, y, 2), 1e-12);
}

TEST(RelatePow_sums_powers) {
  vector<double> x{1.0, 2.0, 3.0};
  EXPECT_NEAR(3.0, RelatePow(x, 3, 0), 1e-12);
  EXPECT_NEAR(6.0, RelatePow(x, 3, 1), 1e-12);
  EXPECT_NEAR(14.0, RelatePow(x, 3, 2), 1e-12);
}

TEST(RelateMutiXY_sums_weighted_powers) {
  vector<double> x{1.0, 2.0};
  vector<double> y{3.0, 4.0};
  EXPECT_NEAR(7.0, RelateMutiXY(x, y, 2, 0), 1e-12);
  EXPECT_NEAR(11.0, RelateMutiXY(x, y, 2, 1), 1e-12);
  EXPECT_NEAR(19.0, RelateMutiXY(x, y, 2, 2), 1e-12);
}

TEST(EMatrix_fits_exact_quadratic) {
  // y = 2x^2 - 3x + 1
  vector<double> x{-2.0, -1.0, 0.0, 1.0, 2.0, 3.0};
  vector<double> y;
  for (size_t i = 0; i < x.size(); ++i) y.push_back(2 * x[i] * x[i] - 3 * x[i] + 1);

  double coefficient[4] = {0, 0, 0, 0};
  EMatrix(x, y, (int)x.size(), 3, coefficient);
  EXPECT_NEAR(1.0, coefficient[1], 1e-8);
  EXPECT_NEAR(-3.0, coefficient[2], 1e-8);
  EXPECT_NEAR(2.0, coefficient[3], 1e-8);
}

TEST(EMatrix_fits_exact_line_with_two_terms) {
  // y = 5x + 2
  vector<double> x{0.0, 1.0, 2.0, 3.0};
  vector<double> y{2.0, 7.0, 12.0, 17.0};
  double coefficient[3] = {0, 0, 0};
  EMatrix(x, y, (int)x.size(), 2, coefficient);
  EXPECT_NEAR(2.0, coefficient[1], 1e-8);
  EXPECT_NEAR(5.0, coefficient[2], 1e-8);
}

TEST(cal_R2_is_one_for_perfect_quadratic_fit) {
  vector<double> x{-2.0, -1.0, 0.0, 1.0, 2.0, 3.0};
  vector<double> y;
  for (size_t i = 0; i < x.size(); ++i) y.push_back(2 * x[i] * x[i] - 3 * x[i] + 1);

  double coefficient[4] = {0, 1.0, -3.0, 2.0};
  EXPECT_NEAR(1.0, cal_R2(x, y, coefficient), 1e-10);
}

TEST(cal_R2_penalises_a_wrong_fit) {
  vector<double> x{0.0, 1.0, 2.0, 3.0};
  vector<double> y{0.0, 1.0, 4.0, 9.0};
  double flat[4] = {0, 0.0, 0.0, 0.0};  // predicts 0 everywhere
  double r2 = cal_R2(x, y, flat);
  EXPECT_TRUE(r2 < 1.0);
}

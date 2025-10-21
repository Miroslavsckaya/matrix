#include "tests.h"

#define TEST(testname, matrixA, n, expected_values)           \
  START_TEST(testname) {                                      \
    matrix_t A;                                               \
    matrix_t result;                                          \
    matrix_t expected;                                        \
                                                              \
    create_matrix(n, n, &A);                                  \
    create_matrix(n, n, &expected);                           \
                                                              \
    fill_matrix(n, n, &A, matrixA);                           \
    fill_matrix(n, n, &expected, expected_values);            \
    int res = inverse_matrix(&A, &result);                    \
                                                              \
    ck_assert_int_eq(eq_matrix(&expected, &result), SUCCESS); \
                                                              \
    remove_matrix(&A);                                        \
    remove_matrix(&result);                                   \
    remove_matrix(&expected);                                 \
                                                              \
    ck_assert_int_eq(res, OK);                                \
  }                                                           \
  END_TEST

/* Basic */
TEST(basic1x1_1, ((double[]){2}), 1, ((double[]){0.5}))
TEST(basic1x1_2, ((double[]){10}), 1, ((double[]){0.1}))
TEST(basic1x1_3, ((double[]){1}), 1, ((double[]){1}))
TEST(basic2x2_1, ((double[]){3, 6, 9, 1}), 2,
     ((double[]){-0.019608, 0.117647, 0.176471, -0.058824}))
TEST(basic2x2_2, ((double[]){1, 0, 0, 1}), 2, ((double[]){1, 0, 0, 1}))
TEST(basic2x2_3, ((double[]){-1, 1, 1, 1}), 2,
     ((double[]){-0.5, 0.5, 0.5, 0.5}))
TEST(basic2x2_4, ((double[]){4, 7, 2, 6}), 2,
     ((double[]){0.6, -0.7, -0.2, 0.4}))
TEST(basic3x3_1, ((double[]){1, 2, 3, 0, 1, 4, 5, 6, 0}), 3,
     ((double[]){-24, 18, 5, 20, -15, -4, -5, 4, 1}))
TEST(basic3x3_2, ((double[]){0, 1, 0, 0, 0, 1, 1, 0, 0}), 3,
     ((double[]){0, 0, 1, 1, 0, 0, 0, 1, 0}))
TEST(basic3x3_3, ((double[]){1, 2, 3, 0, 1, 4, 0, 0, 1}), 3,
     ((double[]){1, -2, 5, 0, 1, -4, 0, 0, 1}))
TEST(basic3x3_4, ((double[]){5, 0, 0, 4, 3, 0, 21, 2, 23}), 3,
     ((double[]){0.2, 0, 0, -0.266667, 0.333333, 0, -0.159420, -0.028986,
                 0.043478}))
TEST(basic7x7_1,
     ((double[]){7,  0, 0,  7,   4, 100, 33,  0,  7,   0,  0,  235, 7,
                 3,  6, 0,  35,  0, 6,   2,   12, 0,   0,  0,  1,   8,
                 23, 8, 1,  48,  3, 8,   387, 3,  17,  89, 98, 21,  45,
                 8,  3, 89, 100, 8, 343, 99,  33, 124, 37}),
     7, ((double[]){0.207353,  0.019246,  0.047093,  -0.886543, 0.004227,
                    -0.003065, -0.004655, 0.163887,  -0.072491, 0.040329,
                    -0.678872, 0.056310,  -0.011882, -0.003880, 0.032571,
                    -0.016778, 0.026916,  -0.141775, 0.012436,  -0.004922,
                    0.000362,  -0.369240, 0.050373,  -0.153864, 1.528285,
                    -0.057723, 0.023469,  0.014768,  -0.004902, 0.006453,
                    -0.001366, 0.018926,  -0.001672, 0.000347,  0.000133,
                    0.091304,  -0.018032, 0.014265,  -0.344227, 0.017146,
                    -0.007014, -0.001176, -0.211441, 0.039093,  -0.020412,
                    0.904691,  -0.040407, 0.016884,  0.001403}))
TEST(basic7x7_2, ((double[]){7, 0, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 35,
                             0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 3, 0,
                             0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 37}),
     7,
     ((double[]){0.142857, 0, 0, 0, 0, 0, 0, 0, 0.142857, 0, 0, 0, 0, 0, 0, 0,
                 0.028571, 0, 0, 0, 0, 0, 0, 0, 1,        0, 0, 0, 0, 0, 0, 0,
                 0.333333, 0, 0, 0, 0, 0, 0, 0, 0.125,    0, 0, 0, 0, 0, 0, 0,
                 0.027027}))
TEST(basic7x7_3,
     ((double[]){7, 0, 0, 0,  0,  0,  0,  6, 7, 0,  0, 0, 0, 0,  23, 45, 35,
                 0, 0, 0, 0,  5,  23, 10, 1, 0, 0,  0, 1, 2, 9,  1,  3,  0,
                 0, 8, 1, 12, 32, 3,  8,  0, 9, 23, 7, 3, 2, 24, 37}),
     7, ((double[]){0.142857,  0,         0,         0,         0,
                    0,         0,         -0.122449, 0.142857,  0,
                    0,         0,         0,         0,         0.063557,
                    -0.183673, 0.028571,  0,         0,         0,
                    0,         1.466472,  -1.448980, -0.285714, 1,
                    0,         0,         0,         -0.645481, 0.938776,
                    0.009524,  -0.333333, 0.333333,  0,         0,
                    -5.846720, 5.701531,  1.096429,  -3.875,    -0.125,
                    0.125,     0,         3.737798,  -3.685604, -0.693951,
                    2.450450,  0.063063,  -0.081081, 0.027027}))

/* Invalid */
START_TEST(null_matrix) {
  matrix_t result;

  int res = inverse_matrix(NULL, &result);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(null_matrix_result) {
  matrix_t A;

  create_matrix(4, 434, &A);

  int res = inverse_matrix(&A, NULL);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrix1) {
  matrix_t A;
  matrix_t result;

  create_matrix(4, 434, &A);

  A.rows = -56;
  int res = inverse_matrix(&A, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrix2) {
  matrix_t A;
  matrix_t result;

  create_matrix(4, 434, &A);

  A.rows = 0;
  int res = inverse_matrix(&A, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrix3) {
  matrix_t A;
  matrix_t result;

  create_matrix(4, 434, &A);

  A.columns = -56;
  int res = inverse_matrix(&A, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrix4) {
  matrix_t A;
  matrix_t result;

  create_matrix(4, 434, &A);

  A.columns = 0;
  int res = inverse_matrix(&A, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrix5) {
  matrix_t A = {NULL, 34, 7};
  matrix_t result;

  int res = inverse_matrix(&A, &result);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(not_square_matrix) {
  matrix_t A;
  matrix_t result;

  create_matrix(3, 7, &A);

  int res = inverse_matrix(&A, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, CALC_ERROR);
}
END_TEST

START_TEST(zero_determinant1) {
  matrix_t A = {NULL, 0, 0};
  matrix_t result = {NULL, 0, 0};

  create_matrix(3, 3, &A);

  A.matrix[0][0] = 0;
  A.matrix[0][1] = 0;
  A.matrix[0][2] = 0;
  A.matrix[1][0] = 0;
  A.matrix[1][1] = 0;
  A.matrix[1][2] = 0;
  A.matrix[2][0] = 0;
  A.matrix[2][1] = 0;
  A.matrix[2][2] = 0;

  int res = inverse_matrix(&A, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, CALC_ERROR);
}
END_TEST

START_TEST(zero_determinant2) {
  matrix_t A = {NULL, 0, 0};
  matrix_t result = {NULL, 0, 0};

  create_matrix(2, 2, &A);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 1;
  A.matrix[1][0] = 1;
  A.matrix[1][1] = 1;

  int res = inverse_matrix(&A, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, CALC_ERROR);
}
END_TEST

Suite *inverse_matrix_suite() {
  TCase *tc_basic, *tc_invalid;

  Suite *s = suite_create("inverse_matrix");

  tc_basic = tcase_create("basic");
  tcase_add_test(tc_basic, basic1x1_1);
  tcase_add_test(tc_basic, basic1x1_2);
  tcase_add_test(tc_basic, basic1x1_3);
  tcase_add_test(tc_basic, basic2x2_1);
  tcase_add_test(tc_basic, basic2x2_2);
  tcase_add_test(tc_basic, basic2x2_3);
  tcase_add_test(tc_basic, basic2x2_4);
  tcase_add_test(tc_basic, basic3x3_1);
  tcase_add_test(tc_basic, basic3x3_2);
  tcase_add_test(tc_basic, basic3x3_3);
  tcase_add_test(tc_basic, basic3x3_4);
  tcase_add_test(tc_basic, basic7x7_1);
  tcase_add_test(tc_basic, basic7x7_2);
  tcase_add_test(tc_basic, basic7x7_3);

  tc_invalid = tcase_create("invalid");
  tcase_add_test(tc_invalid, null_matrix);
  tcase_add_test(tc_invalid, null_matrix_result);
  tcase_add_test(tc_invalid, incorrect_matrix1);
  tcase_add_test(tc_invalid, incorrect_matrix2);
  tcase_add_test(tc_invalid, incorrect_matrix3);
  tcase_add_test(tc_invalid, incorrect_matrix4);
  tcase_add_test(tc_invalid, incorrect_matrix5);
  tcase_add_test(tc_invalid, not_square_matrix);
  tcase_add_test(tc_invalid, zero_determinant1);
  tcase_add_test(tc_invalid, zero_determinant2);

  suite_add_tcase(s, tc_invalid);
  suite_add_tcase(s, tc_basic);

  return s;
}
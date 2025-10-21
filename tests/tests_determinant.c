#include "tests.h"

#define TEST(testname, matrix, n, expected)          \
  START_TEST(testname) {                             \
    matrix_t A;                                      \
    double result;                                   \
                                                     \
    create_matrix(n, n, &A);                         \
    fill_matrix(n, n, &A, matrix);                   \
                                                     \
    int res = determinant(&A, &result);              \
                                                     \
    remove_matrix(&A);                               \
                                                     \
    ck_assert_double_eq_tol(result, expected, 1e-7); \
    ck_assert_int_eq(res, OK);                       \
  }                                                  \
  END_TEST

/* Basic */

TEST(basic1N1, ((double[]){1234}), 1, 1234.);
TEST(basic2N1, ((double[]){0}), 1, 0);
TEST(basic1N2, ((double[]){3, 4, 23, 0}), 2, -92.);
TEST(basic2N2, ((double[]){0, 0, 23, 4}), 2, 0);
TEST(basic3N2, ((double[]){123, -83.6, 0, 0}), 2, 0);
TEST(basic1N3, ((double[]){123, 9, 12, -8, 1, -87, 100, 24, 6}), 3, 176190.);
TEST(basic2N3, ((double[]){123, 9, 12, 0, 0, 0, 100, 24, 6}), 3, 0);
TEST(basic3N3, ((double[]){123, 9, 0, 6, 76, 0, 100, 24, 0}), 3, 0);
TEST(basic1N4,
     ((double[]){1, 2, 4, 5, 9, 10, -9, -2, 7, 12, -11, 3, 0, -1, -7, 8}), 4,
     3303.);
TEST(basic2N4,
     ((double[]){1, 2, 4, 5, 0, 0, 0, 2, 7, 12, -11, 3, 0, -1, -7, 8}), 4, -50);
TEST(basic3N4, ((double[]){1, 2, 4, 5, 0, 0, 0, 2, 7, 0, -11, 3, 0, 0, -7, 8}),
     4, 196);
TEST(basic4N4,
     ((double[]){1, -89, 4, 5, 0, -9, 8, 2, 0, 0, -11, 3, 0, 0, 0, 8}), 4, 792);
TEST(basic5N4, ((double[]){1, -89, 4, 5, 0, 1, 8, 2, 0, 0, 1, 3, 0, 0, 0, 1}),
     4, 1);
TEST(basic6N4, ((double[]){1, -89, 4, 5, 0, 1, 8, 2, 0, 0, 1, 3, 0, 0, 0, 89}),
     4, 89);
TEST(basic7N4, ((double[]){7, 0, 0, 0, 0, 7, 0, 0, 0, 0, 35, 0, 0, 0, 0, 1}), 4,
     1715);
TEST(basic1N7,
     ((double[]){9, 8, 0,  0, 1,  7, 7,  8, 34, 0,  0,  7,  4, 8, 3,  9, 1,
                 0, 5, 8,  2, -9, 8, -1, 4, 5,  7,  9,  -7, 3, 5, -6, 1, 9,
                 5, 7, -7, 3, 9,  5, 1,  8, 9,  12, 89, 56, 1, 3, 2}),
     7, -243996021);
TEST(basic2N7,
     ((double[]){7,  3, 10, 7,   4, 100, 33,  4,  8,   0,  0,  235, 7,
                 3,  6, 0,  35,  8, 6,   2,   12, 9,   7,  2,  1,   8,
                 23, 8, 1,  48,  3, 8,   387, 3,  17,  89, 98, 21,  45,
                 8,  3, 89, 100, 8, 343, 99,  33, 124, 37}),
     7, 1394319097809);

/* Zero determinant */
TEST(zerorow1N4,
     ((double[]){1, 2, 4, 5, 0, 0, 0, 0, 7, 12, -11, 3, 0, -1, -7, 8}), 4, 0);
TEST(zerorow2N4,
     ((double[]){0, 0, 0, 0, 34, 342, 8, 5, 7, 12, -11, 3, 0, -1, -7, 8}), 4,
     0);
TEST(zerorow3N4,
     ((double[]){34, 342, 8, 5, 7, 12, -11, 3, 0, 0, 0, 0, 0, -1, -7, 8}), 4,
     0);
TEST(zerorow4N4,
     ((double[]){34, 342, 8, 5, 7, 12, -11, 3, 0, -1, -7, 8, 0, 0, 0, 0}), 4,
     0);
TEST(zerocolumn1N4,
     ((double[]){0, 342, 8, 5, 0, 12, -11, 3, 0, -1, -7, 8, 0, -9, 89, -67}), 4,
     0);
TEST(zerocolumn2N4,
     ((double[]){342, 0, 8, 5, 12, 0, -11, 3, -1, 0, -7, 8, -9, 0, 89, -67}), 4,
     0);
TEST(zerocolumn3N4,
     ((double[]){342, 8, 0, 5, 12, -11, 0, 3, -1, -7, 0, 8, -9, 89, 0, -67}), 4,
     0);
TEST(zerocolumn4N4,
     ((double[]){342, 8, 5, 0, 12, -11, 3, 0, -1, -7, 8, 0, -9, 89, -67, 0}), 4,
     0);
TEST(zero1N4, ((double[]){1, 1, 0, 0, 0, 0, 1, 8, 0, 0, 1, 0, 0, 0, 8, 4}), 4,
     0);
TEST(zero2N4, ((double[]){1, 0, 0, 0, 34, 0, 0, 3, 0, 0, 0, 0, 0, 8, 8, 4}), 4,
     0);

/* Invalid */
START_TEST(null_matrix) {
  double result;

  int res = determinant(NULL, &result);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(null_matrix_result) {
  matrix_t A;

  create_matrix(4, 434, &A);

  int res = determinant(&A, NULL);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrix1) {
  matrix_t A;
  double result;

  create_matrix(4, 434, &A);

  A.rows = -56;
  int res = determinant(&A, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrix2) {
  matrix_t A;
  double result;

  create_matrix(4, 434, &A);

  A.rows = 0;
  int res = determinant(&A, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrix3) {
  matrix_t A;
  double result;

  create_matrix(4, 434, &A);

  A.columns = -56;
  int res = determinant(&A, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrix4) {
  matrix_t A;
  double result;

  create_matrix(4, 434, &A);

  A.columns = 0;
  int res = determinant(&A, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrix5) {
  matrix_t A = {NULL, 34, 7};
  double result;

  int res = determinant(&A, &result);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(not_square_matrix) {
  matrix_t A;
  double result;

  create_matrix(4, 434, &A);

  int res = determinant(&A, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, CALC_ERROR);
}
END_TEST

Suite *determinant_suite() {
  TCase *tc_basic, *tc_invalid, *tc_zero_determinant;

  Suite *s = suite_create("determinant");

  tc_basic = tcase_create("basic");
  tcase_add_test(tc_basic, basic1N1);
  tcase_add_test(tc_basic, basic2N1);
  tcase_add_test(tc_basic, basic1N2);
  tcase_add_test(tc_basic, basic2N2);
  tcase_add_test(tc_basic, basic3N2);
  tcase_add_test(tc_basic, basic1N3);
  tcase_add_test(tc_basic, basic2N3);
  tcase_add_test(tc_basic, basic3N3);
  tcase_add_test(tc_basic, basic1N4);
  tcase_add_test(tc_basic, basic2N4);
  tcase_add_test(tc_basic, basic3N4);
  tcase_add_test(tc_basic, basic4N4);
  tcase_add_test(tc_basic, basic5N4);
  tcase_add_test(tc_basic, basic6N4);
  tcase_add_test(tc_basic, basic7N4);
  tcase_add_test(tc_basic, basic1N7);
  tcase_add_test(tc_basic, basic2N7);

  tc_zero_determinant = tcase_create("zero determinant");
  tcase_add_test(tc_zero_determinant, zerorow1N4);
  tcase_add_test(tc_zero_determinant, zerorow2N4);
  tcase_add_test(tc_zero_determinant, zerorow3N4);
  tcase_add_test(tc_zero_determinant, zerorow4N4);
  tcase_add_test(tc_zero_determinant, zerocolumn1N4);
  tcase_add_test(tc_zero_determinant, zerocolumn2N4);
  tcase_add_test(tc_zero_determinant, zerocolumn3N4);
  tcase_add_test(tc_zero_determinant, zerocolumn4N4);
  tcase_add_test(tc_zero_determinant, zero1N4);
  tcase_add_test(tc_zero_determinant, zero2N4);

  tc_invalid = tcase_create("invalid");
  tcase_add_test(tc_invalid, null_matrix);
  tcase_add_test(tc_invalid, null_matrix_result);
  tcase_add_test(tc_invalid, incorrect_matrix1);
  tcase_add_test(tc_invalid, incorrect_matrix2);
  tcase_add_test(tc_invalid, incorrect_matrix3);
  tcase_add_test(tc_invalid, incorrect_matrix4);
  tcase_add_test(tc_invalid, incorrect_matrix5);
  tcase_add_test(tc_invalid, not_square_matrix);

  suite_add_tcase(s, tc_invalid);
  suite_add_tcase(s, tc_basic);
  suite_add_tcase(s, tc_zero_determinant);

  return s;
}
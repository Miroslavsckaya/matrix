#include "tests.h"

#define TEST(testname, matrixA, matrixB, rows, columns, expected_values) \
  START_TEST(testname) {                                                 \
    matrix_t A;                                                          \
    matrix_t B;                                                          \
    matrix_t result;                                                     \
    matrix_t expected;                                                   \
                                                                         \
    create_matrix(rows, columns, &A);                                    \
    create_matrix(rows, columns, &B);                                    \
    create_matrix(rows, columns, &expected);                             \
                                                                         \
    fill_matrix(rows, columns, &A, matrixA);                             \
    fill_matrix(rows, columns, &B, matrixB);                             \
    fill_matrix(rows, columns, &expected, expected_values);              \
                                                                         \
    int res = sum_matrix(&A, &B, &result);                               \
                                                                         \
    ck_assert_int_eq(eq_matrix(&expected, &result), SUCCESS);            \
                                                                         \
    remove_matrix(&A);                                                   \
    remove_matrix(&B);                                                   \
    remove_matrix(&result);                                              \
    remove_matrix(&expected);                                            \
                                                                         \
    ck_assert_int_eq(res, OK);                                           \
  }                                                                      \
  END_TEST

/* Basic tests */
TEST(basic1, ((double[]){34, 10, -5, 0.2, 7, 232}),
     ((double[]){-6, 212, 0.89, 37472, 0, 100}), 2, 3,
     ((double[]){28, 222, -4.11, 37472.2, 7, 332}))
TEST(basic2, ((double[]){2.5}), ((double[]){3.0}), 1, 1, ((double[]){5.5}))
TEST(basic3, ((double[]){1, 2, 3, 4, 5, 6}), ((double[]){7, 8, 9, 10, 11, 12}),
     3, 2, ((double[]){8, 10, 12, 14, 16, 18}))
TEST(basic4, ((double[]){1, -2, 3, 0}), ((double[]){4, 5, -1, 2}), 2, 2,
     ((double[]){5, 3, 2, 2}))
TEST(basic5, ((double[]){1, 4, 2, 5, 3, 6, 7, 8, 9}),
     ((double[]){9, 8, 7, 6, 5, 4, 3, 2, 1}), 3, 3,
     ((double[]){10, 12, 9, 11, 8, 10, 10, 10, 10}))
TEST(basic6, ((double[]){0, 0, 0, 0, 0, 0}), ((double[]){0, 0, 0, 0, 0, 0}), 2,
     3, ((double[]){0, 0, 0, 0, 0, 0}))
TEST(basic7, ((double[]){1000.0, -2000.0, 3000.0, 4000.0, -5000.0, 6000.0}),
     ((double[]){6000.0, 5000.0, -4000.0, -3000.0, 2000.0, -1000.0}), 2, 3,
     ((double[]){7000.0, 3000.0, -1000.0, 1000.0, -3000.0, 5000.0}))

/* Invalid tests */
START_TEST(null_matrixA) {
  matrix_t B;
  matrix_t result;

  create_matrix(4, 434, &B);

  int res = sum_matrix(NULL, &B, &result);

  remove_matrix(&B);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(null_matrixB) {
  matrix_t A;
  matrix_t result;

  create_matrix(4, 434, &A);

  int res = sum_matrix(&A, NULL, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(null_matrix_result) {
  matrix_t A;
  matrix_t B;

  create_matrix(4, 434, &A);
  create_matrix(8, 434, &B);

  int res = sum_matrix(&A, &B, NULL);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrixA1) {
  matrix_t A;
  matrix_t B;
  matrix_t result;

  create_matrix(4, 434, &A);
  create_matrix(4, 434, &B);

  A.rows = -56;
  int res = sum_matrix(&A, &B, &result);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrixA2) {
  matrix_t A;
  matrix_t B;
  matrix_t result;

  create_matrix(4, 434, &A);
  create_matrix(4, 434, &B);

  A.rows = 0;
  int res = sum_matrix(&A, &B, &result);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrixA3) {
  matrix_t A;
  matrix_t B;
  matrix_t result;

  create_matrix(4, 434, &A);
  create_matrix(4, 434, &B);

  A.columns = -56;
  int res = sum_matrix(&A, &B, &result);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrixA4) {
  matrix_t A;
  matrix_t B;
  matrix_t result;

  create_matrix(4, 434, &A);
  create_matrix(4, 434, &B);

  A.columns = 0;
  int res = sum_matrix(&A, &B, &result);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrixA5) {
  matrix_t A = {NULL, 34, 7};
  matrix_t B;
  matrix_t result;

  create_matrix(4, 434, &B);

  int res = sum_matrix(&A, &B, &result);

  remove_matrix(&B);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrixB1) {
  matrix_t A;
  matrix_t B;
  matrix_t result;

  create_matrix(4, 434, &A);
  create_matrix(4, 434, &B);

  B.rows = -56;
  int res = sum_matrix(&A, &B, &result);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, ERROR);
}

START_TEST(incorrect_matrixB2) {
  matrix_t A;
  matrix_t B;
  matrix_t result;

  create_matrix(4, 434, &A);
  create_matrix(4, 434, &B);

  B.rows = 0;
  int res = sum_matrix(&A, &B, &result);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrixB3) {
  matrix_t A;
  matrix_t B;
  matrix_t result;

  create_matrix(4, 434, &A);
  create_matrix(4, 434, &B);

  B.columns = -56;
  int res = sum_matrix(&A, &B, &result);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrixB4) {
  matrix_t A;
  matrix_t B;
  matrix_t result;

  create_matrix(4, 434, &A);
  create_matrix(4, 434, &B);

  B.columns = 0;
  int res = sum_matrix(&A, &B, &result);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrixB5) {
  matrix_t A;
  matrix_t B = {NULL, 34, 7};
  matrix_t result;

  create_matrix(4, 434, &A);

  int res = sum_matrix(&A, &B, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_sizes1) {
  matrix_t A;
  matrix_t B;
  matrix_t result;

  create_matrix(123, 45, &A);
  create_matrix(342, 1, &B);

  int res = sum_matrix(&A, &B, &result);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, CALC_ERROR);
}
END_TEST

START_TEST(incorrect_sizes2) {
  matrix_t A;
  matrix_t B;
  matrix_t result;

  create_matrix(5, 45, &A);
  create_matrix(5, 1, &B);

  int res = sum_matrix(&A, &B, &result);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, CALC_ERROR);
}
END_TEST

START_TEST(incorrect_sizes3) {
  matrix_t A;
  matrix_t B;
  matrix_t result;

  create_matrix(34, 6, &A);
  create_matrix(5, 6, &B);

  int res = sum_matrix(&A, &B, &result);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, CALC_ERROR);
}
END_TEST

Suite *sum_matrix_suite() {
  TCase *tc_basic, *tc_invalid;

  Suite *s = suite_create("sum_matrix");

  tc_basic = tcase_create("basic");
  tcase_add_test(tc_basic, basic1);
  tcase_add_test(tc_basic, basic2);
  tcase_add_test(tc_basic, basic3);
  tcase_add_test(tc_basic, basic4);
  tcase_add_test(tc_basic, basic5);
  tcase_add_test(tc_basic, basic6);
  tcase_add_test(tc_basic, basic7);

  tc_invalid = tcase_create("invalid");
  tcase_add_test(tc_invalid, null_matrixA);
  tcase_add_test(tc_invalid, null_matrixB);
  tcase_add_test(tc_invalid, null_matrix_result);
  tcase_add_test(tc_invalid, incorrect_matrixA1);
  tcase_add_test(tc_invalid, incorrect_matrixA2);
  tcase_add_test(tc_invalid, incorrect_matrixA3);
  tcase_add_test(tc_invalid, incorrect_matrixA4);
  tcase_add_test(tc_invalid, incorrect_matrixA5);
  tcase_add_test(tc_invalid, incorrect_matrixB1);
  tcase_add_test(tc_invalid, incorrect_matrixB2);
  tcase_add_test(tc_invalid, incorrect_matrixB3);
  tcase_add_test(tc_invalid, incorrect_matrixB4);
  tcase_add_test(tc_invalid, incorrect_matrixB5);
  tcase_add_test(tc_invalid, incorrect_sizes1);
  tcase_add_test(tc_invalid, incorrect_sizes2);
  tcase_add_test(tc_invalid, incorrect_sizes3);

  suite_add_tcase(s, tc_invalid);
  suite_add_tcase(s, tc_basic);

  return s;
}
#include "tests.h"

#define TEST(testname, matrixA, rows, columns, expected_values) \
  START_TEST(testname) {                                        \
    matrix_t A;                                                 \
    matrix_t result;                                            \
    matrix_t expected;                                          \
                                                                \
    create_matrix(rows, columns, &A);                           \
    create_matrix(columns, rows, &expected);                    \
                                                                \
    fill_matrix(rows, columns, &A, matrixA);                    \
    fill_matrix(columns, rows, &expected, expected_values);     \
                                                                \
    int res = transpose(&A, &result);                           \
                                                                \
    ck_assert_int_eq(eq_matrix(&expected, &result), SUCCESS);   \
                                                                \
    remove_matrix(&A);                                          \
    remove_matrix(&result);                                     \
    remove_matrix(&expected);                                   \
                                                                \
    ck_assert_int_eq(res, OK);                                  \
  }                                                             \
  END_TEST

/* Basic */
TEST(basic1, ((double[]){1, 2, 3, 4}), 2, 2, ((double[]){1, 3, 2, 4}))
TEST(basic2, ((double[]){1, 2, 3, 4, 5, 6, 7, 8, 9}), 3, 3,
     ((double[]){1, 4, 7, 2, 5, 8, 3, 6, 9}))
TEST(basic3, ((double[]){5}), 1, 1, ((double[]){5}))
TEST(basic4,
     ((double[]){1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}), 4, 4,
     ((double[]){1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11, 15, 4, 8, 12, 16}))
TEST(basic5, ((double[]){34, 10, -5, 0.2, 7, 232}), 2, 3,
     ((double[]){34, 0.2, 10, 7, -5, 232}))
TEST(basic6, ((double[]){1, 2, 3, 4, 5, 6}), 3, 2,
     ((double[]){1, 3, 5, 2, 4, 6}))
TEST(basic7, ((double[]){1, 2, 3, 4, 5, 6, 7, 8}), 2, 4,
     ((double[]){1, 5, 2, 6, 3, 7, 4, 8}))

/* Invalid */
START_TEST(null_matrix) {
  matrix_t result;

  int res = transpose(NULL, &result);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(null_matrix_result) {
  matrix_t A;

  create_matrix(4, 434, &A);

  int res = transpose(&A, NULL);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrix1) {
  matrix_t A;
  matrix_t result;

  create_matrix(4, 434, &A);

  A.rows = -56;
  int res = transpose(&A, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrix2) {
  matrix_t A;
  matrix_t result;

  create_matrix(4, 434, &A);

  A.rows = 0;
  int res = transpose(&A, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrix3) {
  matrix_t A;
  matrix_t result;

  create_matrix(4, 434, &A);

  A.columns = -56;
  int res = transpose(&A, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrix4) {
  matrix_t A;
  matrix_t result;

  create_matrix(4, 434, &A);

  A.columns = 0;
  int res = transpose(&A, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrix5) {
  matrix_t A = {NULL, 34, 7};
  matrix_t result;

  int res = transpose(&A, &result);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

Suite *transpose_suite() {
  TCase *tc_basic, *tc_invalid;

  Suite *s = suite_create("transpose");

  tc_basic = tcase_create("basic");
  tcase_add_test(tc_basic, basic1);
  tcase_add_test(tc_basic, basic2);
  tcase_add_test(tc_basic, basic3);
  tcase_add_test(tc_basic, basic4);
  tcase_add_test(tc_basic, basic5);
  tcase_add_test(tc_basic, basic6);
  tcase_add_test(tc_basic, basic7);

  tc_invalid = tcase_create("invalid");
  tcase_add_test(tc_invalid, null_matrix);
  tcase_add_test(tc_invalid, null_matrix_result);
  tcase_add_test(tc_invalid, incorrect_matrix1);
  tcase_add_test(tc_invalid, incorrect_matrix2);
  tcase_add_test(tc_invalid, incorrect_matrix3);
  tcase_add_test(tc_invalid, incorrect_matrix4);
  tcase_add_test(tc_invalid, incorrect_matrix5);

  suite_add_tcase(s, tc_invalid);
  suite_add_tcase(s, tc_basic);

  return s;
}
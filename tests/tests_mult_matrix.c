#include "tests.h"

#define TEST(testname, matrixA, rowsA, columnsA, matrixB, rowsB, columnsB, \
             expected_values)                                              \
  START_TEST(testname) {                                                   \
    matrix_t A;                                                            \
    matrix_t B;                                                            \
    matrix_t result;                                                       \
    matrix_t expected;                                                     \
                                                                           \
    create_matrix(rowsA, columnsA, &A);                                    \
    create_matrix(rowsB, columnsB, &B);                                    \
    create_matrix(rowsA, columnsB, &expected);                             \
                                                                           \
    fill_matrix(rowsA, columnsA, &A, matrixA);                             \
    fill_matrix(rowsB, columnsB, &B, matrixB);                             \
    fill_matrix(rowsA, columnsB, &expected, expected_values);              \
                                                                           \
    int res = mult_matrix(&A, &B, &result);                                \
                                                                           \
    ck_assert_int_eq(eq_matrix(&expected, &result), SUCCESS);              \
                                                                           \
    remove_matrix(&A);                                                     \
    remove_matrix(&B);                                                     \
    remove_matrix(&result);                                                \
    remove_matrix(&expected);                                              \
                                                                           \
    ck_assert_int_eq(res, OK);                                             \
  }                                                                        \
  END_TEST

/* Basic */

TEST(basic1, ((double[]){34, 10, -5, 0.2, 7, 232}), 2, 3,
     ((double[]){-6, 212, 0.89, 37472, 0, 100, 1234, -100, 1, 7, 86, 67}), 3, 4,
     ((double[]){-209, 8173, 11940.26, 1272713, 230.8, 2366.4, 28590.178,
                 22338.4}))
TEST(basic2, ((double[]){2.5}), 1, 1, ((double[]){3.0}), 1, 1,
     ((double[]){7.5}))
TEST(basic3, ((double[]){1, 2, 3, 4}), 2, 2, ((double[]){5, 6, 7, 8}), 2, 2,
     ((double[]){19, 22, 43, 50}))
TEST(basic4, ((double[]){1, -2, 3, 0}), 2, 2, ((double[]){4, 5, -1, 2}), 2, 2,
     ((double[]){6, 1, 12, 15}))
TEST(basic5, ((double[]){1, 4, 2, 5, 3, 6}), 3, 2,
     ((double[]){7, 8, 9, 10, 11, 12}), 2, 3,
     ((double[]){47, 52, 57, 64, 71, 78, 81, 90, 99}))
TEST(basic6, ((double[]){1, 0, 0, 0, 1, 0, 0, 0, 1}), 3, 3,
     ((double[]){1, 2, 3, 4, 5, 6}), 3, 2, ((double[]){1, 2, 3, 4, 5, 6}))
TEST(basic7, ((double[]){35,    24234, -23185,  8,       -74,  123,  10000,
                         7821,  35,    -3678,   -237293, 0,    1,    3847,
                         78,    -891,  234,     891,     745,  3,    -10,
                         378,   201,   -38920,  1234,    999,  -89,  .12,
                         1.354, 212,   2782391, 1,       -234, -999, .1}),
     5, 7, ((double[]){782378239, -8,   20, 45, 223,  67,  1,  -9999, 234, 783,
                       -2828,     -129, 0,  3,  5456, 76,  8,  -7,    12,  -9,
                       76,        3,    25, 10, 87,   666, 12, -5}),
     7, 4,
     ((double[]){
         27384096013,     -9869546,       65757949,       -239370822,
         6118979689137,   -1089871,       -1284066580,    -17577051,
         61025364023,     113708,         4209108,        8943524,
         295729913123.44, -30467395.08,   116815989.44,   3111793.4,
         1710389118.306,  2178625056.768, -7868623834.72, -361055974.57}))

/* Invalid */
START_TEST(null_matrixA) {
  matrix_t B;
  matrix_t result;

  create_matrix(4, 434, &B);

  int res = mult_matrix(NULL, &B, &result);

  remove_matrix(&B);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(null_matrixB) {
  matrix_t A;
  matrix_t result;

  create_matrix(4, 434, &A);

  int res = mult_matrix(&A, NULL, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(null_matrix_result) {
  matrix_t A;
  matrix_t B;

  create_matrix(4, 434, &A);
  create_matrix(8, 434, &B);

  int res = mult_matrix(&A, &B, NULL);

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
  int res = mult_matrix(&A, &B, &result);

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
  int res = mult_matrix(&A, &B, &result);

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
  int res = mult_matrix(&A, &B, &result);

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
  int res = mult_matrix(&A, &B, &result);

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

  int res = mult_matrix(&A, &B, &result);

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
  int res = mult_matrix(&A, &B, &result);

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
  int res = mult_matrix(&A, &B, &result);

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
  int res = mult_matrix(&A, &B, &result);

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
  int res = mult_matrix(&A, &B, &result);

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

  int res = mult_matrix(&A, &B, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_sizes) {
  matrix_t A;
  matrix_t B;
  matrix_t result;

  create_matrix(123, 45, &A);
  create_matrix(342, 1, &B);

  int res = mult_matrix(&A, &B, &result);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, CALC_ERROR);
}
END_TEST

Suite *mult_matrix_suite() {
  TCase *tc_basic, *tc_invalid;

  Suite *s = suite_create("mult_matrix");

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
  tcase_add_test(tc_invalid, incorrect_sizes);

  suite_add_tcase(s, tc_invalid);
  suite_add_tcase(s, tc_basic);

  return s;
}
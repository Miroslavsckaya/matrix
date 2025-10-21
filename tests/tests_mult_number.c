#include "tests.h"

#define TEST(testname, number, values, expected_values, rows, columns) \
  START_TEST(testname) {                                               \
    matrix_t A;                                                        \
    matrix_t expected;                                                 \
    matrix_t result;                                                   \
                                                                       \
    create_matrix(rows, columns, &A);                                  \
    create_matrix(rows, columns, &expected);                           \
                                                                       \
    fill_matrix(rows, columns, &A, values);                            \
    fill_matrix(rows, columns, &expected, expected_values);            \
                                                                       \
    int res = mult_number(&A, number, &result);                        \
                                                                       \
    ck_assert_int_eq(eq_matrix(&expected, &result), SUCCESS);          \
                                                                       \
    remove_matrix(&A);                                                 \
    remove_matrix(&expected);                                          \
    remove_matrix(&result);                                            \
                                                                       \
    ck_assert_int_eq(res, OK);                                         \
  }                                                                    \
  END_TEST

TEST(basic1, 2, ((double[]){45.0, 12., 38., 0., 5., 4.}),
     ((double[]){90., 24., 76., 0., 10., 8.}), 2, 3)
TEST(basic2, 0, ((double[]){45, 12., 38., 0., 5., 4.}),
     ((double[]){0., 0., 0., 0., 0., 0.}), 2, 3)
TEST(basic3, -1, ((double[]){45, 12., 38., 0., 5., 4.}),
     ((double[]){-45, -12, -38, 0., -5, -4}), 2, 3)
TEST(basic4, 234627384,
     ((double[]){2234, 234789.89823, 0., -125634234.78657, 500000000000,
                 7238472384.37482}),
     ((double[]){524157575856., 55088139611331.125, 0, -29477231848814716.,
                 1.17313692e+20, 1698343839702106368.}),
     2, 3)
TEST(basic5, 36478.78,
     ((double[]){2234, 234789.89823, 0., -384728.3748, 1000000, 47383.9}),
     ((double[]){81493594.52, 8564849043.7545586, 0, -14034421744.086742,
                 36478780000, 1728506863.642}),
     3, 2)
TEST(basic6, -25, ((double[]){0, 134, 1., .5, 1, 0.0002, 1.9, 367, 6.66, 25}),
     ((double[]){-0., -3350, -25, -12.5, -25, -0.005, -47.5, -9175, -166.5,
                 -625}),
     5, 2)

TEST(special1, -1,
     ((double[]){INFINITY, INFINITY, 23123., .000000002, 0, 374829.27381293}),
     ((double[]){-INFINITY, -INFINITY, -23123., -.000000002, -0.,
                 -374829.27381293}),
     3, 2)
TEST(special2, NAN,
     ((double[]){INFINITY, INFINITY, 23123., .000000002, 0, 374829.27381293}),
     ((double[]){NAN, NAN, NAN, NAN, NAN, NAN, NAN}), 3, 2)

/* Invalid */
START_TEST(nullmatrix) {
  matrix_t result;

  int res = mult_number(NULL, 6, &result);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(null_result_matrix) {
  matrix_t A;
  create_matrix(2, 3, &A);

  int res = mult_number(&A, 6, NULL);

  remove_matrix(&A);
  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_maxtrix1) {
  matrix_t A = {NULL, 4, 5};
  matrix_t result;

  int res = mult_number(&A, 6, &result);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_maxtrix2) {
  matrix_t A;
  matrix_t result;

  create_matrix(4, 2, &A);

  A.rows = 0;

  int res = mult_number(&A, 6, &result);

  remove_matrix(&A);
  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_maxtrix3) {
  matrix_t A;
  matrix_t result;

  create_matrix(4, 2, &A);

  A.rows = -34;

  int res = mult_number(&A, 6, &result);

  remove_matrix(&A);
  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_maxtrix4) {
  matrix_t A;
  matrix_t result;

  create_matrix(4, 2, &A);

  A.columns = -34;

  int res = mult_number(&A, 6, &result);

  remove_matrix(&A);
  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_maxtrix5) {
  matrix_t A;
  matrix_t result;

  create_matrix(4, 2, &A);

  A.columns = 0;

  int res = mult_number(&A, 6, &result);

  remove_matrix(&A);
  ck_assert_int_eq(res, ERROR);
}
END_TEST

Suite *mult_number_suite() {
  TCase *tc_basic, *tc_special, *tc_invalid;

  Suite *s = suite_create("mult_number_matrix");

  tc_basic = tcase_create("basic");
  tcase_add_test(tc_basic, basic1);
  tcase_add_test(tc_basic, basic2);
  tcase_add_test(tc_basic, basic3);
  tcase_add_test(tc_basic, basic4);
  tcase_add_test(tc_basic, basic5);
  tcase_add_test(tc_basic, basic6);

  tc_special = tcase_create("special");
  tcase_add_test(tc_special, special1);
  tcase_add_test(tc_special, special2);

  tc_invalid = tcase_create("invalid");
  tcase_add_test(tc_invalid, nullmatrix);
  tcase_add_test(tc_invalid, null_result_matrix);
  tcase_add_test(tc_invalid, incorrect_maxtrix1);
  tcase_add_test(tc_invalid, incorrect_maxtrix2);
  tcase_add_test(tc_invalid, incorrect_maxtrix3);
  tcase_add_test(tc_invalid, incorrect_maxtrix4);
  tcase_add_test(tc_invalid, incorrect_maxtrix5);

  suite_add_tcase(s, tc_basic);
  suite_add_tcase(s, tc_special);
  suite_add_tcase(s, tc_invalid);

  return s;
}
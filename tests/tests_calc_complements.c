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
                                                              \
    int res = calc_complements(&A, &result);                  \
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
TEST(basic1x1_1, ((double[]){3}), 1, ((double[]){1}))
TEST(basic1x1_2, ((double[]){-78}), 1, ((double[]){1}))
TEST(basic1x1_3, ((double[]){-278282}), 1, ((double[]){1}))
TEST(basic2x2_1, ((double[]){3, 6, 8, 1}), 2, ((double[]){1, -8, -6, 3}))
TEST(basic2x2_2, ((double[]){90, -1772, 578, 6}), 2,
     ((double[]){6, -578, 1772, 90}))
TEST(basic2x2_3, ((double[]){-3, -123, 3883, 0}), 2,
     ((double[]){0, -3883, 123, -3}))
TEST(basic2x2_4, ((double[]){3, 0, 0, 2}), 2, ((double[]){2, 0, 0, 3}))
TEST(basic3x3_1, ((double[]){46, 3, -7, 89, -33, 1, 8, 5, 334}), 3,
     ((double[]){-11027, -29718, 709, -1037, 15420, -206, -228, -669, -1785}))
TEST(basic3x3_2, ((double[]){46, 0, 0, 89, -33, 0, 8, 5, 334}), 3,
     ((double[]){-11022, -29726, 709, 0, 15364, -230, 0, 0, -1518}))
TEST(basic3x3_3, ((double[]){1, 0, 0, 0, 1, 0, 0, 0, 1}), 3,
     ((double[]){1, 0, 0, 0, 1, 0, 0, 0, 1}))
TEST(basic3x3_4, ((double[]){0, 0, 9, 0, 32, 0, 4, 0, 0}), 3,
     ((double[]){0, 0, -128, 0, -36, 0, -288, 0, 0}))
TEST(basic3x3_5, ((double[]){0, 0, 9, 0, 32, 5, 4, 9, -6}), 3,
     ((double[]){-237, 20, -128, 81, -36, 0, -288, 0, 0}))
TEST(basic4x4_1,
     ((double[]){6, 2, 1, 5, 2, 34, 3, 10, 19, 78, 7, 65, 234, 4, 56, 8}), 4,
     ((double[]){-79548, -32266, 330940, 26332, -14168, -9316, 58580, 9012,
                 8156, 3842, -33700, -4584, 1160, 595, -6250, -380}))
TEST(basic4x4_2, ((double[]){0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}),
     4, ((double[]){0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}))
TEST(basic5x5_1, ((double[]){13, 123, 7, 788, 5,  9,  12, 0,  97, 9, 4, 5, -8,
                             12, 5,   1, 7,   23, 31, -7, -9, -8, 3, 4, 6}),
     5,
     ((double[]){80209,    -43665,  33849,   -6642,   49597,    -858388, 877530,
                 -65976,   -122208, -3082,   914993,  -2244513, -339267, 348948,
                 -1683193, 203160,  -732906, -493908, 118638,   -504606, 695267,
                 -264537,  -222747, 36468,   -735595}))
TEST(basic5x5_2, ((double[]){13, 123, 7, 788, 5, 0,  12, 0, 97, 9, 0, 0, -8,
                             12, 5,   0, 0,   0, 31, -7, 0, 0,  0, 0, 6}),
     5, ((double[]){-17856, 0,       0,     0,      0,     183024, -19344,
                    0,      0,       0,     -15624, 0,     29016,  0,
                    0,      -112752, 60528, -11232, -7488, 0,      -378180,
                    99632,  -37284,  -8736, -38688}))

/* Invalid */
START_TEST(null_matrix) {
  matrix_t result;

  int res = calc_complements(NULL, &result);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(null_matrix_result) {
  matrix_t A;

  create_matrix(4, 434, &A);

  int res = calc_complements(&A, NULL);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrix1) {
  matrix_t A;
  matrix_t result;

  create_matrix(4, 434, &A);

  A.rows = -56;
  int res = calc_complements(&A, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrix2) {
  matrix_t A;
  matrix_t result;

  create_matrix(4, 434, &A);

  A.rows = 0;
  int res = calc_complements(&A, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrix3) {
  matrix_t A;
  matrix_t result;

  create_matrix(4, 434, &A);

  A.columns = -56;
  int res = calc_complements(&A, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrix4) {
  matrix_t A;
  matrix_t result;

  create_matrix(4, 434, &A);

  A.columns = 0;
  int res = calc_complements(&A, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(incorrect_matrix5) {
  matrix_t A = {NULL, 34, 7};
  matrix_t result;

  int res = calc_complements(&A, &result);

  ck_assert_int_eq(res, ERROR);
}
END_TEST

START_TEST(not_square_matrix) {
  matrix_t A;
  matrix_t result;

  create_matrix(3, 7, &A);

  int res = calc_complements(&A, &result);

  remove_matrix(&A);

  ck_assert_int_eq(res, CALC_ERROR);
}
END_TEST

Suite *calc_complements_suite() {
  TCase *tc_basic, *tc_invalid;

  Suite *s = suite_create("calc_complements");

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
  tcase_add_test(tc_basic, basic3x3_5);
  tcase_add_test(tc_basic, basic4x4_1);
  tcase_add_test(tc_basic, basic4x4_2);
  tcase_add_test(tc_basic, basic5x5_1);
  tcase_add_test(tc_basic, basic5x5_2);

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

  return s;
}
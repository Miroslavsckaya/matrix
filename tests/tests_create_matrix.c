#include "tests.h"

#define TEST(testname, n, m)                \
  START_TEST(testname) {                    \
    matrix_t matrix = {NULL, 0, 0};         \
    int res = create_matrix(n, m, &matrix); \
    ck_assert_int_eq(res, OK);              \
    ck_assert_int_eq(n, matrix.rows);       \
    ck_assert_int_eq(m, matrix.columns);    \
    ck_assert_ptr_nonnull(matrix.matrix);   \
    remove_matrix(&matrix);                 \
  }                                         \
  END_TEST

#define INVALIDTEST(testname, n, m)         \
  START_TEST(testname) {                    \
    matrix_t matrix = {NULL, 0, 0};         \
    int res = create_matrix(n, m, &matrix); \
    ck_assert_int_eq(res, ERROR);           \
    remove_matrix(&matrix);                 \
  }                                         \
  END_TEST

TEST(normal_4x5, 4, 5)
TEST(normal_25x25, 25, 25)
TEST(normal_123x1, 123, 1)
TEST(normal_1x123, 1, 123)
TEST(normal_col, 3442, 1)
TEST(normal_row, 1, 231)

INVALIDTEST(negative_index1, -1, -1)
INVALIDTEST(negative_index2, -1, 45)
INVALIDTEST(negative_index3, 23, -34)
INVALIDTEST(zero_index1, 0, 0)
INVALIDTEST(zero_index2, 0, 2)
INVALIDTEST(zero_index3, 4, 0)
INVALIDTEST(zero_negative1, -4, 0)
INVALIDTEST(zero_negative2, 0, 43)
// INVALIDTEST(maxXmax, INT_MAX, INT_MAX)

START_TEST(null_matrix) {
  int res = create_matrix(23, 45, NULL);
  ck_assert_int_eq(res, 1);
}
END_TEST

Suite *create_matrix_suite() {
  TCase *tc_basic, *tc_invalid;

  Suite *s = suite_create("\n create_matrix");

  tc_basic = tcase_create("basic");
  tcase_add_test(tc_basic, normal_4x5);
  tcase_add_test(tc_basic, normal_25x25);
  tcase_add_test(tc_basic, normal_123x1);
  tcase_add_test(tc_basic, normal_1x123);
  tcase_add_test(tc_basic, normal_col);
  tcase_add_test(tc_basic, normal_row);
  // tcase_add_test(tc_basic, normal_maxXmax);

  tc_invalid = tcase_create("invalid");
  tcase_add_test(tc_invalid, negative_index1);
  tcase_add_test(tc_invalid, negative_index2);
  tcase_add_test(tc_invalid, negative_index3);
  tcase_add_test(tc_invalid, zero_index1);
  tcase_add_test(tc_invalid, zero_index2);
  tcase_add_test(tc_invalid, zero_index3);
  tcase_add_test(tc_invalid, zero_negative1);
  tcase_add_test(tc_invalid, zero_negative2);
  tcase_add_test(tc_invalid, null_matrix);
  // tcase_add_test(tc_invalid, maxXmax);

  suite_add_tcase(s, tc_basic);
  suite_add_tcase(s, tc_invalid);

  return s;
}
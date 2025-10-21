#include "tests.h"

START_TEST(basic_test_equal1) {
  matrix_t A, B;
  create_matrix(3, 3, &A);
  create_matrix(3, 3, &B);

  A.matrix[0][0] = 1.1234567;
  A.matrix[0][1] = 2.2345678;
  A.matrix[0][2] = 12345.123;
  A.matrix[1][0] = 0.0001234;
  A.matrix[1][1] = -1.345788;
  A.matrix[1][2] = 3234345.454331;
  A.matrix[2][0] = -100;
  A.matrix[2][1] = 0;
  A.matrix[2][2] = 45665564.789987342;

  B.matrix[0][0] = 1.1234567;
  B.matrix[0][1] = 2.2345678;
  B.matrix[0][2] = 12345.123;
  B.matrix[1][0] = 0.0001234;
  B.matrix[1][1] = -1.345788;
  B.matrix[1][2] = 3234345.454331;
  B.matrix[2][0] = -100;
  B.matrix[2][1] = 0;
  B.matrix[2][2] = 45665564.789987342;

  int res = eq_matrix(&A, &B);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, SUCCESS);
}
END_TEST

START_TEST(basic_test_equal2) {
  matrix_t A, B;
  create_matrix(3, 3, &A);
  create_matrix(3, 3, &B);

  A.matrix[0][0] = 1.1234568;
  A.matrix[0][1] = 2.2345679;
  A.matrix[0][2] = 12345.123;
  A.matrix[1][0] = 0.0001231;
  A.matrix[1][1] = -1.345788;
  A.matrix[1][2] = 3234345.454331;
  A.matrix[2][0] = -100;
  A.matrix[2][1] = 0;
  A.matrix[2][2] = 45665564.789987237;

  B.matrix[0][0] = 1.1234567;
  B.matrix[0][1] = 2.2345678;
  B.matrix[0][2] = 12345.123;
  B.matrix[1][0] = 0.0001234;
  B.matrix[1][1] = -1.345788;
  B.matrix[1][2] = 3234345.454331;
  B.matrix[2][0] = -100;
  B.matrix[2][1] = 0;
  B.matrix[2][2] = 45665564.789987342;

  int res = eq_matrix(&A, &B);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, SUCCESS);
}
END_TEST

START_TEST(basic_test_equal3) {
  matrix_t A, B;
  create_matrix(3, 2, &A);
  create_matrix(3, 2, &B);

  A.matrix[0][0] = 1.1234568;
  A.matrix[0][1] = 2.2345679;
  A.matrix[1][0] = 0.0001231;
  A.matrix[1][1] = -1.345788;
  A.matrix[2][0] = -100;
  A.matrix[2][1] = 0;

  B.matrix[0][0] = 1.1234567;
  B.matrix[0][1] = 2.2345678;
  B.matrix[1][0] = 0.0001234;
  B.matrix[1][1] = -1.345788;
  B.matrix[2][0] = -100;
  B.matrix[2][1] = 0;

  int res = eq_matrix(&A, &B);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, SUCCESS);
}
END_TEST

START_TEST(basic_test_equal4) {
  matrix_t A, B;
  create_matrix(2, 3, &A);
  create_matrix(2, 3, &B);

  A.matrix[0][0] = 1.1234568;
  A.matrix[0][1] = 2.2345679;
  A.matrix[0][2] = 0.0001231;
  A.matrix[1][0] = -1.345788;
  A.matrix[1][1] = -100;
  A.matrix[1][2] = 0;

  B.matrix[0][0] = 1.1234567;
  B.matrix[0][1] = 2.2345678;
  B.matrix[0][2] = 0.0001234;
  B.matrix[1][0] = -1.345788;
  B.matrix[1][1] = -100;
  B.matrix[1][2] = 0;

  int res = eq_matrix(&A, &B);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, SUCCESS);
}
END_TEST

START_TEST(basic_test_equal5) {
  matrix_t A, B;
  create_matrix(2, 3, &A);
  create_matrix(2, 3, &B);

  A.matrix[0][0] = 1.1234567;
  A.matrix[0][1] = 2.2345678;
  A.matrix[0][2] = 0.0001234;
  A.matrix[1][0] = -1.345788;
  A.matrix[1][1] = -100.0000001;
  A.matrix[1][2] = 0.0000009;

  B.matrix[0][0] = 1.1234569;
  B.matrix[0][1] = 2.2345678;
  B.matrix[0][2] = 0.0001238;
  B.matrix[1][0] = -1.345788;
  B.matrix[1][1] = -100;
  B.matrix[1][2] = 0;

  int res = eq_matrix(&A, &B);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, SUCCESS);
}
END_TEST

START_TEST(basic_test_equal6) {
  matrix_t A, B;
  create_matrix(2, 3, &A);
  create_matrix(2, 3, &B);

  A.matrix[0][0] = 9999999999999999999.7789078934212313;
  A.matrix[0][1] = 6789873452723465282895.34758394578573454;
  A.matrix[0][2] = 34758758458375397.3423641;
  A.matrix[1][0] = 0.0000001;
  A.matrix[1][1] = -100.0000001;
  A.matrix[1][2] = 0.0000009;

  B.matrix[0][0] = 9999999999999999999.778907364728;
  B.matrix[0][1] = 6789873452723465282895.3475837845749;
  B.matrix[0][2] = 34758758458375397.34236477236472347;
  B.matrix[1][0] = 0.0000003;
  B.matrix[1][1] = -100;
  B.matrix[1][2] = 0;

  int res = eq_matrix(&A, &B);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, SUCCESS);
}
END_TEST

START_TEST(basic_test_different1) {
  matrix_t A, B;
  create_matrix(3, 3, &A);
  create_matrix(3, 3, &B);

  A.matrix[0][0] = 1.1234567;
  A.matrix[0][1] = 2.2345678;
  A.matrix[0][2] = 12345.123;
  A.matrix[1][0] = 0.0001234;
  A.matrix[1][1] = -1.345788;
  A.matrix[1][2] = 3234345.454331;
  A.matrix[2][0] = -100;
  A.matrix[2][1] = 0;
  A.matrix[2][2] = 45665564.789987342;

  B.matrix[0][0] = 0;
  B.matrix[0][1] = 2.2345678;
  B.matrix[0][2] = 12345.123;
  B.matrix[1][0] = 0.0001234;
  B.matrix[1][1] = -1.345788;
  B.matrix[1][2] = 3234345.454331;
  B.matrix[2][0] = -100;
  B.matrix[2][1] = 0;
  B.matrix[2][2] = 45665564.789987342;

  int res = eq_matrix(&A, &B);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, FAILURE);
}
END_TEST

START_TEST(basic_test_different2) {
  matrix_t A, B;
  create_matrix(3, 3, &A);
  create_matrix(4, 3, &B);

  A.matrix[0][0] = 1.1234567;
  A.matrix[0][1] = 2.2345678;
  A.matrix[0][2] = 12345.123;
  A.matrix[1][0] = 0.0001234;
  A.matrix[1][1] = -1.345788;
  A.matrix[1][2] = 3234345.454331;
  A.matrix[2][0] = -100;
  A.matrix[2][1] = 0;
  A.matrix[2][2] = 45665564.789987342;

  B.matrix[0][0] = 1.1234567;
  B.matrix[0][1] = 2.2345678;
  B.matrix[0][2] = 12345.123;
  B.matrix[1][0] = 0.0001234;
  B.matrix[1][1] = -1.345788;
  B.matrix[1][2] = 3234345.454331;
  B.matrix[2][0] = -100;
  B.matrix[2][1] = 0;
  B.matrix[2][2] = 45665564.789987342;
  B.matrix[3][0] = 57348.65;
  B.matrix[3][1] = 0.0000008;
  B.matrix[3][2] = 786;

  int res = eq_matrix(&A, &B);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, FAILURE);
}
END_TEST

START_TEST(basic_test_different3) {
  matrix_t A, B;
  create_matrix(3, 3, &A);
  create_matrix(3, 4, &B);

  A.matrix[0][0] = 1.1234567;
  A.matrix[0][1] = 2.2345678;
  A.matrix[0][2] = 12345.123;
  A.matrix[1][0] = 0.0001234;
  A.matrix[1][1] = -1.345788;
  A.matrix[1][2] = 3234345.454331;
  A.matrix[2][0] = -100;
  A.matrix[2][1] = 0;
  A.matrix[2][2] = 45665564.789987342;

  B.matrix[0][0] = 1.1234567;
  B.matrix[0][1] = 2.2345678;
  B.matrix[0][2] = 12345.123;
  B.matrix[0][3] = 57348.65;
  B.matrix[1][0] = 0.0001234;
  B.matrix[1][1] = -1.345788;
  B.matrix[1][2] = 3234345.454331;
  B.matrix[1][3] = 0.0000008;
  B.matrix[2][0] = -100;
  B.matrix[2][1] = 0;
  B.matrix[2][2] = 45665564.789987342;
  B.matrix[2][3] = 786;

  int res = eq_matrix(&A, &B);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, FAILURE);
}
END_TEST

START_TEST(basic_test_different4) {
  matrix_t A, B;
  create_matrix(2, 3, &A);
  create_matrix(2, 3, &B);

  A.matrix[0][0] = 9999999999999999999.7789079934212313;
  A.matrix[0][1] = 6789873452723465282895.34758394578573454;
  A.matrix[0][2] = 34758758458375397.3423641;
  A.matrix[1][0] = 0.000001;
  A.matrix[1][1] = -100.000001;
  A.matrix[1][2] = 0.0000009;

  B.matrix[0][0] = 9999999999999999999.778905364728;
  B.matrix[0][1] = 6789873452723465282895.3475837845749;
  B.matrix[0][2] = 34758758458375397.34236477236472347;
  B.matrix[1][0] = 0.000003;
  B.matrix[1][1] = -100;
  B.matrix[1][2] = 0;

  int res = eq_matrix(&A, &B);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, FAILURE);
}
END_TEST

START_TEST(basic_test_different5) {
  matrix_t A, B;
  create_matrix(3, 3, &A);
  create_matrix(3, 3, &B);

  A.matrix[0][0] = 1.123458;
  A.matrix[0][1] = 2.2345678;
  A.matrix[0][2] = 12345.123;
  A.matrix[1][0] = 0.0001234;
  A.matrix[1][1] = -1.345788;
  A.matrix[1][2] = 3234345.454331;
  A.matrix[2][0] = -100;
  A.matrix[2][1] = 0;
  A.matrix[2][2] = 45665564.789987342;

  B.matrix[0][0] = 1.123456;
  B.matrix[0][1] = 2.2345678;
  B.matrix[0][2] = 12345.123;
  B.matrix[1][0] = 0.0001234;
  B.matrix[1][1] = -1.345788;
  B.matrix[1][2] = 3234345.454331;
  B.matrix[2][0] = -100;
  B.matrix[2][1] = 0;
  B.matrix[2][2] = 45665564.789987342;

  int res = eq_matrix(&A, &B);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, FAILURE);
}
END_TEST

START_TEST(invalid1) {
  matrix_t A, B;
  create_matrix(3, 3, &A);
  create_matrix(3, 3, &B);

  A.matrix[0][0] = 1.1234567;
  A.matrix[0][1] = 2.2345678;
  A.matrix[0][2] = 12345.123;
  A.matrix[1][0] = 0.0001234;
  A.matrix[1][1] = -1.345788;
  A.matrix[1][2] = 3234345.454331;
  A.matrix[2][0] = -100;
  A.matrix[2][1] = 0;
  A.matrix[2][2] = 45665564.789987342;

  B.matrix[0][0] = 1.1234567;
  B.matrix[0][1] = 2.2345678;
  B.matrix[0][2] = 12345.123;
  B.matrix[1][0] = 0.0001234;
  B.matrix[1][1] = -1.345788;
  B.matrix[1][2] = 3234345.454331;
  B.matrix[2][0] = -100;
  B.matrix[2][1] = 0;
  B.matrix[2][2] = 45665564.789987342;

  A.columns = -3;
  int res = eq_matrix(&A, &B);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, FAILURE);
}
END_TEST

START_TEST(invalid2) {
  matrix_t A, B;
  create_matrix(3, 3, &A);
  create_matrix(3, 3, &B);

  A.matrix[0][0] = 1.1234567;
  A.matrix[0][1] = 2.2345678;
  A.matrix[0][2] = 12345.123;
  A.matrix[1][0] = 0.0001234;
  A.matrix[1][1] = -1.345788;
  A.matrix[1][2] = 3234345.454331;
  A.matrix[2][0] = -100;
  A.matrix[2][1] = 0;
  A.matrix[2][2] = 45665564.789987342;

  B.matrix[0][0] = 1.1234567;
  B.matrix[0][1] = 2.2345678;
  B.matrix[0][2] = 12345.123;
  B.matrix[1][0] = 0.0001234;
  B.matrix[1][1] = -1.345788;
  B.matrix[1][2] = 3234345.454331;
  B.matrix[2][0] = -100;
  B.matrix[2][1] = 0;
  B.matrix[2][2] = 45665564.789987342;

  A.rows = -3;
  int res = eq_matrix(&A, &B);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, FAILURE);
}
END_TEST

START_TEST(invalid3) {
  matrix_t A, B;
  create_matrix(3, 3, &A);
  create_matrix(3, 3, &B);

  A.matrix[0][0] = 1.1234567;
  A.matrix[0][1] = 2.2345678;
  A.matrix[0][2] = 12345.123;
  A.matrix[1][0] = 0.0001234;
  A.matrix[1][1] = -1.345788;
  A.matrix[1][2] = 3234345.454331;
  A.matrix[2][0] = -100;
  A.matrix[2][1] = 0;
  A.matrix[2][2] = 45665564.789987342;

  B.matrix[0][0] = 1.1234567;
  B.matrix[0][1] = 2.2345678;
  B.matrix[0][2] = 12345.123;
  B.matrix[1][0] = 0.0001234;
  B.matrix[1][1] = -1.345788;
  B.matrix[1][2] = 3234345.454331;
  B.matrix[2][0] = -100;
  B.matrix[2][1] = 0;
  B.matrix[2][2] = 45665564.789987342;

  B.columns = -3;
  int res = eq_matrix(&A, &B);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, FAILURE);
}
END_TEST

START_TEST(invalid4) {
  matrix_t A, B;
  create_matrix(3, 3, &A);
  create_matrix(3, 3, &B);

  A.matrix[0][0] = 1.1234567;
  A.matrix[0][1] = 2.2345678;
  A.matrix[0][2] = 12345.123;
  A.matrix[1][0] = 0.0001234;
  A.matrix[1][1] = -1.345788;
  A.matrix[1][2] = 3234345.454331;
  A.matrix[2][0] = -100;
  A.matrix[2][1] = 0;
  A.matrix[2][2] = 45665564.789987342;

  B.matrix[0][0] = 1.1234567;
  B.matrix[0][1] = 2.2345678;
  B.matrix[0][2] = 12345.123;
  B.matrix[1][0] = 0.0001234;
  B.matrix[1][1] = -1.345788;
  B.matrix[1][2] = 3234345.454331;
  B.matrix[2][0] = -100;
  B.matrix[2][1] = 0;
  B.matrix[2][2] = 45665564.789987342;

  B.rows = -3;
  int res = eq_matrix(&A, &B);

  remove_matrix(&A);
  remove_matrix(&B);

  ck_assert_int_eq(res, FAILURE);
}
END_TEST

START_TEST(invalid5) {
  matrix_t A;
  create_matrix(3, 3, &A);

  int res = eq_matrix(&A, NULL);

  remove_matrix(&A);

  ck_assert_int_eq(res, FAILURE);
}
END_TEST

START_TEST(invalid6) {
  matrix_t B;
  create_matrix(3, 3, &B);

  int res = eq_matrix(NULL, &B);

  remove_matrix(&B);

  ck_assert_int_eq(res, FAILURE);
}
END_TEST

START_TEST(invalid7) {
  matrix_t B = {NULL, 4, 5};
  matrix_t A;
  create_matrix(3, 3, &A);

  int res = eq_matrix(&B, &A);

  remove_matrix(&A);

  ck_assert_int_eq(res, FAILURE);
}
END_TEST

START_TEST(invalid8) {
  matrix_t A = {NULL, 4, 5};
  matrix_t B;
  create_matrix(3, 3, &B);

  int res = eq_matrix(&B, &A);

  remove_matrix(&B);

  ck_assert_int_eq(res, FAILURE);
}
END_TEST

Suite *eq_matrix_suite() {
  TCase *tc_basic, *tc_invalid;

  Suite *s = suite_create("eq_matrix");

  tc_basic = tcase_create("basic");
  tcase_add_test(tc_basic, basic_test_equal1);
  tcase_add_test(tc_basic, basic_test_equal2);
  tcase_add_test(tc_basic, basic_test_equal3);
  tcase_add_test(tc_basic, basic_test_equal4);
  tcase_add_test(tc_basic, basic_test_equal5);
  tcase_add_test(tc_basic, basic_test_equal6);
  tcase_add_test(tc_basic, basic_test_different1);
  tcase_add_test(tc_basic, basic_test_different2);
  tcase_add_test(tc_basic, basic_test_different3);
  tcase_add_test(tc_basic, basic_test_different4);
  tcase_add_test(tc_basic, basic_test_different5);

  tc_invalid = tcase_create("basic");
  tcase_add_test(tc_invalid, invalid1);
  tcase_add_test(tc_invalid, invalid2);
  tcase_add_test(tc_invalid, invalid3);
  tcase_add_test(tc_invalid, invalid4);
  tcase_add_test(tc_invalid, invalid5);
  tcase_add_test(tc_invalid, invalid6);
  tcase_add_test(tc_invalid, invalid7);
  tcase_add_test(tc_invalid, invalid8);

  suite_add_tcase(s, tc_basic);
  suite_add_tcase(s, tc_invalid);

  return s;
}
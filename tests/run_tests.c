#include <stdlib.h>

#include "tests.h"

int main(void) {
  int number_failed;
  Suite *suites[] = {create_matrix_suite(), eq_matrix_suite(),
                     mult_number_suite(),   mult_matrix_suite(),
                     sum_matrix_suite(),    sub_matrix_suite(),
                     transpose_suite(),     calc_complements_suite(),
                     determinant_suite(),   inverse_matrix_suite()};

  SRunner *sr = srunner_create(suites[0]);

  for (size_t i = 1; i < sizeof(suites) / sizeof(suites[0]); i++) {
    srunner_add_suite(sr, suites[i]);
  }

  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}

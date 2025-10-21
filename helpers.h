#ifndef HELPERS_H
#define HELPERS_H

#include "matrix.h"

void fill_matrix(int rows, int columns, matrix_t *matrix, double *values);
int matrix_is_valid(matrix_t *m);
int compare_matrix(matrix_t *A, matrix_t *B);
int matrix_negate(matrix_t *M, matrix_t *result);
double culc_mult(matrix_t *A, matrix_t *B, int i, int j);
int get_minor(matrix_t *A, matrix_t *minor, int row, int column);
int copy_matrix(matrix_t *A, matrix_t *B);
int get_row_not_zero_item(matrix_t A, int column);
void swap_rows(matrix_t *A, int i1, int i2);
int has_zero_row(matrix_t *A);
int has_zero_column(matrix_t *A);
double bareiss(matrix_t *A);
int algebraic_complements(matrix_t *A, matrix_t *result);

#endif
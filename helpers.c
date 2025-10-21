#include "helpers.h"

#include <math.h>
#include <string.h>

int matrix_is_valid(matrix_t *m) {
  return (m && (m->columns > 0) && (m->rows > 0) && m->matrix);
}

int compare_matrix(matrix_t *A, matrix_t *B) {
  int code = SUCCESS;

  for (int i = 0; i < A->rows && code; i++) {
    for (int j = 0; j < A->columns && code; j++) {
      if (fabs(A->matrix[i][j] - B->matrix[i][j]) >= DELTA) code = FAILURE;
    }
  }
  return code;
}

void fill_matrix(int rows, int columns, matrix_t *matrix, double *values) {
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < columns; j++) {
      matrix->matrix[i][j] = values[columns * i + j];
    }
  }
}

int matrix_negate(matrix_t *M, matrix_t *result) {
  return mult_number(M, -1, result);
}

double culc_mult(matrix_t *A, matrix_t *B, int row, int column) {
  int steps = A->columns;

  double res = 0;

  for (int i = 0; i < steps; i++) {
    res += A->matrix[row][i] * B->matrix[i][column];
  }

  return res;
}

int get_minor(matrix_t *A, matrix_t *minor, int row, int column) {
  int code = OK;
  int im = 0;
  int jm = 0;
  int n = (A->rows - 1) > 0 ? A->rows - 1 : 1;

  if (!create_matrix(n, n, minor)) {
    for (int i = 0; i < A->rows; i++) {
      if (i == row) continue;

      jm = 0;
      for (int j = 0; j < A->columns; j++) {
        if (j == column) continue;

        minor->matrix[im][jm] = A->matrix[i][j];

        jm++;
      }

      im++;
    }

    if (!(A->rows - 1)) minor->matrix[0][0] = 1;

  } else {
    code = ERROR;
  }

  return code;
}

int copy_matrix(matrix_t *A, matrix_t *B) {
  int code = OK;

  if (!create_matrix(A->rows, A->columns, B)) {
    for (int i = 0; i < A->rows; i++) {
      memcpy(B->matrix[i], A->matrix[i], A->columns * sizeof(double));
    }
  } else {
    code = ERROR;
  }

  return code;
}

int get_row_not_zero_item(matrix_t A, int k) {
  int res = -1;

  for (int i = k; i < A.rows; i++) {
    if (A.matrix[i][k] && res == -1) res = i;
  }

  return res;
}

void swap_rows(matrix_t *A, int i1, int i2) {
  double *tmp = A->matrix[i1];
  A->matrix[i1] = A->matrix[i2];
  A->matrix[i2] = tmp;
}

int has_zero_row(matrix_t *A) {
  int code = 0;

  for (int i = 0; i < A->rows; i++) {
    if (!code) {
      code = 1;
      for (int j = 0; j < A->columns; j++) {
        if (A->matrix[i][j]) code = 0;
      }
    }
  }

  return code;
}

int has_zero_column(matrix_t *A) {
  int code = 0;

  for (int j = 0; j < A->columns; j++) {
    if (!code) {
      code = 1;
      for (int i = 0; i < A->rows; i++) {
        if (A->matrix[i][j]) code = 0;
      }
    }
  }

  return code;
}

double bareiss(matrix_t *A) {
  int not_zero_index;
  double res;
  int sign = 1;
  double pivot = 1;
  int zero_flag = 0;

  for (int k = 0; k < A->rows - 1 && !zero_flag; k++) {
    if (!A->matrix[k][k]) {
      not_zero_index = get_row_not_zero_item(*A, k);
      if (not_zero_index != -1) {
        swap_rows(A, k, not_zero_index);
        sign *= -1;
      } else {
        zero_flag = 1;
      }
    }

    for (int i = k + 1; i < A->rows && !zero_flag; i++) {
      for (int j = k + 1; j < A->columns; j++) {
        A->matrix[i][j] = (A->matrix[i][j] * A->matrix[k][k] -
                           A->matrix[i][k] * A->matrix[k][j]) /
                          pivot;
      }
    }
    pivot = A->matrix[k][k];
  }

  if (zero_flag)
    res = 0;
  else
    res = A->matrix[A->rows - 1][A->rows - 1] * sign;

  return res;
}

int algebraic_complements(matrix_t *A, matrix_t *result) {
  int code = OK;
  matrix_t minor;
  double determ;

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      if (!get_minor(A, &minor, i, j)) {
        determinant(&minor, &determ);
        result->matrix[i][j] = (i + j) % 2 ? -determ : determ;

        remove_matrix(&minor);
      } else {
        code = ERROR;
      }
    }
  }
  return code;
}
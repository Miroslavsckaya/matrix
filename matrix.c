#include "matrix.h"

#include <stdlib.h>

#include "helpers.h"

int create_matrix(int rows, int columns, matrix_t *result) {
  int code = OK;

  if (!result || rows < 1 || columns < 1) return ERROR;

  double **buf = NULL;
  double *ptr = NULL;
  buf = malloc(sizeof(double *) * rows + sizeof(double) * columns * rows);

  if (buf) {
    ptr = (double *)(buf + rows);

    for (int i = 0; i < rows; i++) {
      buf[i] = ptr + columns * i;
    }
    result->matrix = buf;
    result->columns = columns;
    result->rows = rows;
  } else {
    code = ERROR;
  }

  return code;
}

void remove_matrix(matrix_t *A) {
  if (A) {
    free(A->matrix);
    A->columns = 0;
    A->rows = 0;
  }
}

int eq_matrix(matrix_t *A, matrix_t *B) {
  if (!matrix_is_valid(A) || !matrix_is_valid(B)) return FAILURE;

  int code = SUCCESS;

  if ((A->columns != B->columns) || (A->rows != B->rows)) code = FAILURE;

  if (code) code = compare_matrix(A, B);

  return code;
}

int sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int rows, columns;
  int code = OK;

  if (!matrix_is_valid(A) || !matrix_is_valid(B) || !result)
    code = ERROR;
  else if ((A->columns != B->columns) || (A->rows != B->rows))
    code = CALC_ERROR;

  if (code) return code;

  rows = A->rows;
  columns = A->columns;

  if (!create_matrix(rows, columns, result)) {
    for (int i = 0; i < rows; i++) {
      for (int j = 0; j < columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
      }
    }
  } else {
    code = ERROR;
  }

  return code;
}

int sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (!matrix_is_valid(B)) return ERROR;

  int code;
  matrix_t negated_B;

  code = matrix_negate(B, &negated_B);

  if (!code) code = sum_matrix(A, &negated_B, result);

  remove_matrix(&negated_B);

  return code;
}

int mult_number(matrix_t *A, double number, matrix_t *result) {
  if (!matrix_is_valid(A) || !result) return ERROR;

  int code = OK;

  int rows = A->rows;
  int columns = A->columns;

  if (!create_matrix(rows, columns, result)) {
    for (int i = 0; i < rows; i++) {
      for (int j = 0; j < columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] * number;
      }
    }
  } else {
    code = ERROR;
  }

  return code;
}

int mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int code = OK;

  if (!matrix_is_valid(A) || !matrix_is_valid(B) || !result)
    code = ERROR;
  else if (A->columns != B->rows)
    code = CALC_ERROR;

  if (code) return code;

  int rows = A->rows;
  int columns = B->columns;

  if (!create_matrix(rows, columns, result)) {
    for (int i = 0; i < rows; i++) {
      for (int j = 0; j < columns; j++) {
        result->matrix[i][j] = culc_mult(A, B, i, j);
      }
    }
  } else {
    code = ERROR;
  }

  return code;
}

int transpose(matrix_t *A, matrix_t *result) {
  if (!matrix_is_valid(A) || !result) return ERROR;

  int code = OK;
  int rows = A->columns;
  int columns = A->rows;

  if (!create_matrix(rows, columns, result)) {
    for (int i = 0; i < rows; i++) {
      for (int j = 0; j < columns; j++) {
        result->matrix[i][j] = A->matrix[j][i];
      }
    }
  } else {
    code = ERROR;
  }

  return code;
}

int determinant(matrix_t *A, double *result) {
  int code = OK;
  matrix_t B;

  if (!matrix_is_valid(A) || !result)
    code = ERROR;
  else if (A->columns != A->rows)
    code = CALC_ERROR;

  if (code) return code;

  if (A->columns == 1) {
    *result = A->matrix[0][0];
  } else if (A->columns == 2) {
    *result =
        A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
  } else if (A->columns == 3) {
    *result = A->matrix[0][0] * A->matrix[1][1] * A->matrix[2][2] +
              A->matrix[0][1] * A->matrix[1][2] * A->matrix[2][0] +
              A->matrix[0][2] * A->matrix[1][0] * A->matrix[2][1] -
              A->matrix[0][2] * A->matrix[1][1] * A->matrix[2][0] -
              A->matrix[0][1] * A->matrix[1][0] * A->matrix[2][2] -
              A->matrix[0][0] * A->matrix[1][2] * A->matrix[2][1];
  } else if (has_zero_row(A) || has_zero_column(A)) {
    *result = 0;
  } else {
    if (!copy_matrix(A, &B)) {
      *result = bareiss(&B);
      remove_matrix(&B);
    } else {
      code = ERROR;
    }
  }

  return code;
}

int calc_complements(matrix_t *A, matrix_t *result) {
  int code = OK;

  if (!matrix_is_valid(A) || !result)
    code = ERROR;
  else if (A->columns != A->rows)
    code = CALC_ERROR;

  if (code) return code;

  if (!create_matrix(A->rows, A->columns, result)) {
    code = algebraic_complements(A, result);
  } else {
    code = ERROR;
  }

  return code;
}

int inverse_matrix(matrix_t *A, matrix_t *result) {
  int code = OK;
  double determ;
  matrix_t complements = {NULL, 0, 0};
  matrix_t transpose_complements = {NULL, 0, 0};

  if (!matrix_is_valid(A) || !result) {
    code = ERROR;
  } else {
    code = determinant(A, &determ);

    if (code || !determ) code = CALC_ERROR;
  }

  if (code) return code;

  code = calc_complements(A, &complements);

  if (!code) {
    code = transpose(&complements, &transpose_complements);
    if (!code) {
      code = mult_number(&transpose_complements, 1 / determ, result);
    }
  }

  remove_matrix(&complements);
  remove_matrix(&transpose_complements);

  return code;
}
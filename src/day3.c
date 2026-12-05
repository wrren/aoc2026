#include <stdio.h>
#include <stdlib.h>
#include <string.h>

size_t num_aligned_squares(size_t row, size_t column, char *map,
                           size_t length) {
  size_t squares = 0;
  if (map[column + (row * length)] == '#') {
    for (size_t k = column + 1; k < length; k++) {
      if (map[k + (row * length)] == '#') {
        size_t side = k - column;

        if ((row + side) < length &&
            map[column + ((row + side) * length)] == '#' &&
            map[k + ((row + side) * length)] == '#') {
          ++squares;
        }
      }
    }
  }

  return squares;
}

size_t num_rotated_squares(size_t row, size_t column, char *map,
                           size_t length) {
  size_t squares = 0;
  if (map[column + (row * length)] == '#') {
    for (size_t r_i = row; r_i < length; r_i++) {
      for (size_t c_j = column + 1; c_j < length; c_j++) {
        if (map[c_j + (r_i * length)] == '#') {
          size_t col_diff = (c_j - column);
          size_t row_diff = (r_i - row);

          if (c_j > row_diff && (r_i + col_diff) < length &&
              map[(c_j - row_diff) + ((r_i + col_diff) * length)] == '#' &&
              (row + col_diff) < length && column >= row_diff &&
              map[(column - row_diff) + ((row + col_diff) * length)] == '#') {
            ++squares;
          }
        }
      }
    }
  }

  return squares;
}

int main(int argc, char **argv) {
  int status = EXIT_FAILURE;
  FILE *input = NULL;
  char line[256];
  char *map = NULL;
  size_t rows = 0;
  size_t cols = 0;
  size_t aligned_squares = 0;
  size_t rotated_squares = 0;
  size_t side = 0;
  if (argc < 2) {
    printf("%s <input>\n", argv[0]);
    return EXIT_FAILURE;
  }

  input = fopen(argv[1], "r");
  if (input == NULL) {
    printf("failed to open input file\n");
    goto cleanup;
  }

  while (fscanf(input, "%s", line) == 1) {
    if (cols == 0) {
      cols = strnlen(line, 256);
      map = malloc(cols * cols);
    }
    memcpy(map + (rows * cols), line, cols);
    rows++;
  }

  for (size_t i = 0; i < rows; i++) {
    for (size_t j = 0; j < cols; j++) {
      aligned_squares += num_aligned_squares(i, j, map, rows);
      rotated_squares += num_rotated_squares(i, j, map, rows);
    }
  }

  printf("%zu aligned squares found\n", aligned_squares);
  printf("%zu rotated squares found\n", rotated_squares);

cleanup:

  if (input != NULL) {
    fclose(input);
  }

  return status;
}

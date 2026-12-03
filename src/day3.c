#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
  int status = EXIT_FAILURE;
  FILE *input = NULL;
  char line[256];
  char *map = NULL;
  size_t rows = 0;
  size_t cols = 0;
  size_t squares = 0;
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
      if (map[j + (i * rows)] == '#') {
        for (size_t k = j + 1; k < cols; k++) {
          if (map[k + (i * rows)] == '#') {
            side = k - j;

            if ((i + side) < rows && map[j + ((i + side) * rows)] == '#' &&
                map[k + ((i + side) * rows)] == '#') {
              ++squares;
            }
          }
        }
      }
    }
  }

  printf("%zu squares found\n", squares);

cleanup:

  if (input != NULL) {
    fclose(input);
  }

  return status;
}

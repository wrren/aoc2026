#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _id_count {
  int id;
  int count;
} id_count;

int main(int argc, char **argv) {
  int result = EXIT_FAILURE;
  if (argc <= 1) {
    printf("%s [input.txt]\n", argv[0]);
    return result;
  }

  FILE *input = fopen(argv[1], "r");
  int i = 0;
  int highest = 0;
  int lowest = INT_MAX;
  size_t buffer_size = 0;
  int *ids = NULL;
  id_count top3[3] = {{0, 0}, {0, 0}, {0, 0}};
  id_count bottom3[3] = {{0, INT_MAX}, {0, INT_MAX}, {0, INT_MAX}};
  if (input == NULL) {
    goto cleanup;
  }

  while (!feof(input)) {
    if (fscanf(input, "%d", &i) == 1) {
      if (i > highest) {
        highest = i;
      }
      if (i < lowest) {
        lowest = i;
      }
    }
  }

  rewind(input);

  buffer_size = highest - lowest;
  printf("Highest: %d, Lowest: %d, Count: %d\n", highest, lowest,
         highest - lowest);
  ids = (int *)malloc(buffer_size * sizeof(int));
  if (ids == NULL) {
    printf("allocation failed\n");
    goto cleanup;
  }
  memset(ids, 0, buffer_size * sizeof(int));

  while (!feof(input)) {
    if (fscanf(input, "%d", &i) == 1) {
      ids[i - lowest]++;
    }
  }

  for (size_t i = 0; i < buffer_size; i++) {
    int id = i + lowest;
    int count = ids[i];
    if (count == 0) {
      continue;
    }

    if (count < bottom3[0].count) {
      bottom3[2] = bottom3[1];
      bottom3[1] = bottom3[0];
      bottom3[0].id = id;
      bottom3[0].count = count;
    } else if (count < bottom3[1].count) {
      bottom3[2] = bottom3[1];
      bottom3[1].id = id;
      bottom3[1].count = count;
    } else if (count < bottom3[2].count) {
      bottom3[2].id = id;
      bottom3[2].count = count;
    }

    if (count > top3[0].count) {
      top3[2] = top3[1];
      top3[1] = top3[0];

      top3[0].id = id;
      top3[0].count = count;
    } else if (count > top3[1].count) {
      top3[2] = top3[1];
      top3[1].id = id;
      top3[1].count = count;
    } else if (count > top3[2].count) {
      top3[2].id = id;
      top3[2].count = count;
    }
  }

  printf("Top IDs:\n\n");

  for (size_t i = 0; i < 3; i++) {
    printf("ID %d: %d\n", top3[i].id, top3[i].count);
  }

  printf("%d\n", top3[0].id * top3[1].id * top3[2].id);

  printf("Bottom IDs:\n\n");

  for (size_t i = 0; i < 3; i++) {
    printf("ID %d: %d\n", bottom3[i].id, bottom3[i].count);
  }

  printf("%d\n", bottom3[0].id * bottom3[1].id * bottom3[2].id);

cleanup:

  if (input != NULL) {
    fclose(input);
  }

  return EXIT_SUCCESS;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char* waypoints = "roygbv";
static const size_t num_waypoints = 6;

void reprogram(char* program) {
  const char* ideal = "rvbgyo";
  for(size_t i = 0; i < strlen(ideal); i++) {
    const char needle[] = { ideal[i], '\0' };
    char* hit = strstr(program, needle);
    while(hit != NULL) {
      // Hit on current position, move forward
      if(hit == program) {
        program++;
        if(*program == '\0') {
          return;
        }
      } else if(hit == NULL) {
        break;
      } else {
        char temp = *program;
        *program = *hit;
        *hit = temp;
      }

      hit = strstr(program, needle);
    }
  }
}

size_t calculate_distance(const char* program) {
  size_t distance = 0;

  for(size_t i = 0; i < strlen(program); i++) {
    if(program[i] < 'a' || program[i] > 'z') {
      continue;
    }
    ++distance;
    while(waypoints[distance % num_waypoints] != program[i]) {
      ++distance;
    }
  }

  return distance;
}

int main(int argc, char** argv) {
  int result = EXIT_FAILURE;

  if(argc < 2) {
    printf("%s [program]\n", argv[0]);
    return EXIT_FAILURE;
  }

  char* program = argv[1];

  printf("distance: %zu\n", calculate_distance(program));

  reprogram(program);
  printf("reprogrammed: %s\n", program);

  printf("ideal distance: %zu\n", calculate_distance(program));

  return EXIT_SUCCESS;
}

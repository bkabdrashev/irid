// gcc -g -Wall -Wextra -Wshadow -Wno-unused-parameter -pedantic -fms-extensions -lm -fsanitize=address,undefined $(llvm-config --cflags --libs core analysis bitwriter passes native support target) main.c -o build/main && build/main
#include "includes.h"

const char *__asan_default_options() {
  return "abort_on_error=1 poison_history_size=2048";
}

int main(int argc, char** argv) {
  arena_test();
  float_test();
  parse_test();
  // diag_test();
  ir_test();
  sem_test();
  llvm_test();
  irid_sem_path("snake.irid");
  // irid_sem_path("test.irid");
  // irid_run_path("snake.irid");
  // irid_run_path("test.irid");
  return 0;
}

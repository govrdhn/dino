#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

struct termios orignal;

void restore_termios_config() {
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &orignal);
  printf("Restored termios config!");
}

void turn_off_echo_and_canonical_mode() {
  struct termios raw;

  tcgetattr(STDIN_FILENO, &orignal);
  raw = orignal;
  raw.c_lflag = raw.c_lflag & (~(ICANON | ECHO));
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

int main() {
  turn_off_echo_and_canonical_mode();
  atexit(restore_termios_config);
}

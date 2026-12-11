#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

struct termios orignal;

void restore_termios_config() {
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &orignal);
  printf("Restored termios config!\n");
}

void turn_off_echo_and_canonical_mode() {
  struct termios raw;

  tcgetattr(STDIN_FILENO, &orignal);
  raw = orignal;
  raw.c_lflag = raw.c_lflag & (~(ICANON | ECHO));
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void handle_signal_interrupt(int signal) {
  restore_termios_config();
  printf("Program interrupted by signal %d\n", signal);
}

int main() {
  turn_off_echo_and_canonical_mode();
  signal(SIGINT, handle_signal_interrupt);
  atexit(restore_termios_config);
}

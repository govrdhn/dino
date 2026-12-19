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
  raw.c_cc[VMIN] = 0;
  raw.c_cc[VTIME] = 0;
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void handle_signal_interrupt(int signal) {
  restore_termios_config();
  printf("Program interrupted by signal %d\n", signal);
}

void enter_alternate_screen() {
  printf("\033[?1049h\033[H");
  fflush(stdout);
}

void exit_alternate_screen() {
  printf("\033[?1049l");
  fflush(stdout);
}

void hide_cursor() {
  printf("\033[?25l");
  fflush(stdout);
}

void show_cursor() {
  printf("\033[?25h");
  fflush(stdout);
}

int main() {
  turn_off_echo_and_canonical_mode();
  signal(SIGINT, handle_signal_interrupt);
  atexit(restore_termios_config);

  enter_alternate_screen();
  hide_cursor();

  char ch;
  int i = 0;
  while (ch != 'q') {
    read(STDIN_FILENO, &ch, 1);
    printf("%d\n", i);
    i++;
  }

  exit_alternate_screen();
  show_cursor();
  return 0;
}

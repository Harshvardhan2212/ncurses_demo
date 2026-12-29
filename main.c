#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>

#define ERROR_MACRO(msg, code)                                                 \
  do {                                                                         \
    perror(msg);                                                               \
    exit(code);                                                                \
  } while (0)

int main(int argc, char **argv) {
  if (argc < 2) {
    ERROR_MACRO("need atleast two args", 1);
  }
  FILE *fd;
  fd = fopen(argv[1], "r");
  if (fd == NULL)
    ERROR_MACRO("error opeing file", 2);

  initscr();
  box(stdscr, 0, 0);

  getch();
  printf("hellow world");
  return 0;
}

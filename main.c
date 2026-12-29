#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>

#define ERROR_MACRO(msg, code)                                                 \
  do {                                                                         \
    perror(msg);                                                               \
    exit(code);                                                                \
  } while (0)

void paint_screen(FILE *fd, WINDOW *window, int height) {

  char *buffer = NULL;
  size_t length = 0;
  size_t rbit;
  int i = 0;
  while ((rbit = getline(&buffer, &length, fd)) != -1) {
    wprintw(window, "%s", buffer);
    // waddchnstr(window, buffer, rbit);
    if (i == height)
      break;
    i++;
  }

  box(window, 0, 0);
  wrefresh(window);
  free(buffer);
}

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

  refresh();

  int container_height, container_width;
  getmaxyx(stdscr, container_height, container_width);
  WINDOW *main_scr;
  main_scr = newwin(container_height - 2, container_width - 2, 1, 1);
  paint_screen(fd, main_scr, container_height - 2);
  delwin(main_scr);
  getch();
  endwin();
  return 0;
}

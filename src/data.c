#include <ncurses.h>
#include <stdio.h>
#include "data.h"
#include "terminal.h"


void load_file(const char *filename)
{
  init_pair(1, COLOR_RED, -1);
  init_pair(3, COLOR_WHITE, -1); // COLOR_GRAY
  init_pair(2, 255, -1); // COLOR_PURE_WHITE

  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    printw("Error: Could not open file '%s'\n", filename);
    return;
  }

  char buffer[256];
  attron(COLOR_PAIR(3));

  while (fgets(buffer, sizeof(buffer), file) != NULL) {
    printw("%s", buffer);
  }

  attroff(COLOR_PAIR(3));
  fclose(file);
}

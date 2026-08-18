#include "terminal.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <ncurses.h>
#include "data.h"
#include <sys/time.h>

void print_color(char character, int color_pair_id)
{
  attron(COLOR_PAIR(color_pair_id));
  printw("%c", character); 
  attroff(COLOR_PAIR(color_pair_id));
}

void show_final(int wpm)
{
  attron(COLOR_PAIR(3));
  if (wpm > 400){;
    printw("Your Speed: _Infinity_ I knew you will cheat ;)\n");
  } else {
    printw("Your Speed: %d WPM\n", wpm);
  }
  printw("Test is finished, You can use Ctrl+C to quit.");
  attroff(COLOR_PAIR(3));

  refresh();
}

void terminal(const char* filename)
{
  // INIT Curses
  initscr();
  raw();
  noecho();
  keypad(stdscr, TRUE);
  start_color();
  
  use_default_colors();

  init_pair(1, COLOR_RED, -1);
  init_pair(3, COLOR_WHITE, -1); // COLOR_GRAY
  init_pair(2, 255, -1); // COLOR_PURE_WHITE

  load_file(filename);

  int max_y, max_x;
  getmaxyx(stdscr, max_y, max_x);

  int end_y, end_x;
  getyx(stdscr, end_y, end_x);

  // Walk backwards to find the true end of the text
  while (true) {
    if (end_x > 0) {
      end_x--;
    } else if (end_y > 0) {
      end_y--;
      end_x = max_x - 1;
    } else {
      break;
    }

    char screen_char = mvinch(end_y, end_x) & A_CHARTEXT;
    if (screen_char != ' ' && screen_char != '\0') {
      end_x++;
      if (end_x >= max_x) {
        end_x = 0;
        end_y++;
      }
      break;
    }
  }

  refresh();
  move(0, 0);

  int user_input; 
  char saved_original_char = 0;
  char current_screen_char;
  
  bool has_error = false;
  bool test_end = false;

  struct timeval start_time, end_time;
  bool timer_started = false;
  int total_chars = 0;

  while((user_input = getch()) != 3) {
    
    if (test_end) {
        continue; 
    }

    if (!timer_started) {
      gettimeofday(&start_time, NULL);
      timer_started = true;
    }

    int y, x;
    getyx(stdscr, y, x);

    current_screen_char = mvinch(y, x) & A_CHARTEXT;

    // Handle Backspace
    if (user_input == KEY_BACKSPACE || user_input == 127 || user_input == 8) {
      
      // Only backspace if we have actually typed a mistake
      if (has_error) {

        has_error = false;
        
        if (x > 0) {
          // --- Same Line Backspace ---
          move(y, x - 1);
          print_color(saved_original_char, 3);
          move(y, x - 1);
        } 
        else if (y > 0) {
          // --- Multi-Line Backspace ---
          int prev_y = y - 1;
          int prev_x = max_x - 1;
          
          while (prev_x > 0) {
            char screen_char = mvinch(prev_y, prev_x) & A_CHARTEXT;
            if (screen_char != ' ') {
              break;
            }
            prev_x--;
          }

          move(prev_y, prev_x);
          print_color(saved_original_char, 3);
          move(prev_y, prev_x);
        }
      }
    }
    // Handle Window Resizing
    else if (user_input == KEY_RESIZE) {
      getmaxyx(stdscr, max_y, max_x);
      refresh();
      continue;
    }
    // Handle Normal Typing
    else {
      if (has_error) continue;

      // Handle Enter Key
      if ((user_input == '\n' || user_input == '\r') && !test_end) {
        bool at_eol = true;
        for (int i = x; i < max_x; i++) {
          if ((mvinch(y, i) & A_CHARTEXT) != ' ') {
            at_eol = false;
            break;
          }
        }
        if (at_eol) {
          move(y + 1, 0);
          total_chars++;
          continue;
        }
      }

      if (user_input == current_screen_char) {
        saved_original_char = 0;
        print_color(user_input, 2); // Correct
        total_chars++;
      } else {
        saved_original_char = current_screen_char;
        has_error = true;
        if (current_screen_char == ' ')
          current_screen_char = '_';
        print_color(current_screen_char, 1); // Mistake
      }
    }

    // Win Check
    if (!has_error) {
      int curr_y, curr_x;
      getyx(stdscr, curr_y, curr_x);

      if (curr_y == end_y && curr_x == end_x) {
        test_end = true;

        gettimeofday(&end_time, NULL);

        double seconds = (end_time.tv_sec - start_time.tv_sec) + (end_time.tv_usec - start_time.tv_usec) / 1000000.0;

        double minutes = seconds / 60.0;

        int wpm = (int)(((double)total_chars / 5.0) / minutes);

        clear();
        show_final(wpm);
      }
    }

    refresh();
  }

  endwin();
}

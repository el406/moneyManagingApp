#include <ncurses.h>
#include <panel.h>
#include <stdio.h>

WINDOW *create_newwin(int height, int width, int starty, int startx);
WINDOW *create_homescreen(int height, int width, int starty, int startx,
                          int tabnum);
void displayBalanceInfo();
void genDepositDirectory();
void runActionTree();
void genDebtDirectory();

static double balance = 0.0;
static double debt[10];
static char *debtnotes[10];
static int tabNum = 0;
static int columnNum = 0;
static FILE *data,*debtContexts, *depositContexts;
int main() {
  WINDOW *mainWindow;

  initscr();
  cbreak();
  noecho();
  curs_set(0);

  int mainHeight, mainWidth, mainX, mainY;
  int ch;

  // heigh definitions
  mainHeight = LINES - 10;
  mainWidth = COLS - 10;
  mainX = (LINES - mainHeight) / 2;
  mainY = (COLS - mainWidth) / 2;
  while (true) {
    refresh();
    mainWindow = create_homescreen(mainHeight, mainWidth, mainX, mainY, tabNum);
    char input = getch();
    switch (input) {
    case 'q':
      endwin();
      return 0;
    case 'l':
      tabNum = (tabNum + 1) % 3;
      columnNum = 0;
      break;
    case 'h':
      tabNum = --tabNum >= 0 ? tabNum : 2;
      columnNum = 0;
      break;
    case 'k':
      columnNum = --columnNum >= 0 ? columnNum : 0;
      break;
    case 'j':
      columnNum++;
      break;
    case 'e':

      break;
    }
  }
  return 0;
}

inline void displayBalanceInfo() {
  attroff(A_UNDERLINE);
  mvprintw(7, 8, "Name: Eric Lee");
  mvprintw(8, 8, "Balance: $%f", balance);
  double sum;
  for (int i = 0; i < 10; ++i) {
    sum += debt[i];
  }
  mvprintw(9, 8, "Total Debt: %f", sum);
  mvprintw(10, 8, "Total DIfference: %f", balance - sum);
  columnNum %= 4;
  attron(A_STANDOUT);
  switch (columnNum) {
  case 0:
    mvprintw(7, 8, "Name: Eric Lee");
    break;
  case 1:
    mvprintw(8, 8, "Balance: $%f", balance);
    break;
  case 2:
    mvprintw(9, 8, "Total Debt: %f", sum);
    break;
  case 3:
    mvprintw(10, 8, "Total DIfference: %f", balance - sum);
    break;
  }
  attroff(A_STANDOUT);
}

inline void genDebtDirectory() {}

WINDOW *create_newwin(int height, int width, int starty, int startx) {
  WINDOW *local_win;

  local_win = newwin(height, width, starty, startx);
  // wborder(local_win, '*', '|', '-', '-', '|', '*', '*', '*');
  box(local_win, 0, 0);
  /* 0, 0 gives default characters
   * for the vertical and horizontal
   * lines			*/
  wrefresh(local_win); /* Show that box 		*/

  return local_win;
}

WINDOW *create_homescreen(int height, int width, int starty, int startx,
                          int tabnum) {

  WINDOW *local_win;
  local_win = create_newwin(height, width, starty, startx);
  mvprintw(3, startx, "Eric Lee's Money");
  mvprintw(starty, startx + 1, " ");
  mvprintw(starty, startx + 2, "Balance");
  mvprintw(starty, startx + 11, "Deposit");
  mvprintw(starty, startx + 20, "Debt List");
  mvprintw(starty, startx + 30, " ");
  attron(A_UNDERLINE);
  switch (tabnum) {
  case 0:
    mvprintw(starty, startx + 2, "Balance");
    displayBalanceInfo();
    break;
  case 1:
    mvprintw(starty, startx + 11, "Deposit");
    break;
  case 2:
    mvprintw(starty, startx + 20, "Debt List");
    break;
  }
  attroff(A_UNDERLINE);
  return local_win;
}

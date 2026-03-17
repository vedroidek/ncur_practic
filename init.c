#include <ncurses.h>
#ifndef INIT_H_
#define INIT_H_

__attribute__((constructor))
void init_func(void) {
    initscr();
    curs_set(0);
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
}


#endif /* INIT_H_ */

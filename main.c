#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <time.h>
#include <ncurses.h>
#define WIDTH 48
#define HEIGHT 24


typedef struct {
	int y_ax;
	int x_ax;
	char *content;
} Field;

void set_timestamp(Field *f, int color_pair_num, char* time);


int main(void) {

    char outstr[32];
    char outstr1[12];
    char* labels[4] = {"ARRIVED", "HOSPIT ", "ENDHOSP", " FREE  "};
    time_t t;
    struct tm *tmp;
    t = time(NULL);
    tmp = localtime(&t);
    strftime(outstr, sizeof(outstr), " %x %A ", tmp);
    strftime(outstr1, sizeof(outstr1), " %H:%M ", tmp);

    int y_axis;
	int x_axis;

    initscr();
    curs_set(0);
    cbreak();
    noecho();
    getmaxyx(stdscr, y_axis, x_axis);

	if (!has_colors()) {
		endwin();
		fprintf(stderr, "Your terminal does not support color\n");
		return 1;
	} else
		start_color();

    init_pair(1, 7, 4); // white on blue
    init_pair(2, 2, 0); // green on black
    init_pair(3, 3, 0); // yellow on black
    init_pair(4, 3, 0); // black on yellow
    
    attron(COLOR_PAIR(3));
    box(stdscr, 0, 0); // borders
    attroff(COLOR_PAIR(3));


    int coordsXHead1 = 4;
    int coordsXHead2 = 16;
    int coordsXHead3 = 28;
    int coordsXHead4 = 40;

	Field head1 = {3, coordsXHead1, labels[0]};
    Field head2 = {3, coordsXHead2, labels[1]};
    Field head3 = {3, coordsXHead3, labels[2]};
    Field head4 = {3, coordsXHead4, labels[3]};

    Field time1 = {4, coordsXHead1, ""};
    Field time2 = {4, coordsXHead2, ""};
    Field time3 = {4, coordsXHead3, ""};
    Field time4 = {4, coordsXHead4, ""};


    attron(COLOR_PAIR(2) | A_BOLD);
    mvprintw(0, 10, "%s", outstr);
    attroff(COLOR_PAIR(2) | A_BOLD);
	
	attron(COLOR_PAIR(1) | A_BOLD);
    mvprintw(head1.y_ax, head1.x_ax, "%s", head1.content);
    mvprintw(head2.y_ax, head2.x_ax, "%s", head2.content);
    mvprintw(head3.y_ax, head3.x_ax, "%s", head3.content);
    mvprintw(head4.y_ax, head4.x_ax, "%s", head4.content);
	attroff(COLOR_PAIR(1) | A_BOLD);


    attron(COLOR_PAIR(2) | A_STANDOUT);
    mvprintw(y_axis-3, 3, "Specify the input field: ");
    char ch = getch();

    while (ch != 'q') {

        switch (ch)
        {
        case 'q':
            break;
        case 'a':
            mvprintw(y_axis-2, 3, "For save press %c again: ", ch);
            if (getch() != ch) break;
            set_timestamp(&time1, 4, outstr1);
            move(y_axis-2, 1);
            clrtoeol();
            break;
        case 'h':
            mvprintw(y_axis-2, 3, "For save press %c again: ", ch);
            if (getch() != ch) break;
            set_timestamp(&time2, 4, outstr1);
            move(y_axis-2, 1);
            clrtoeol();
            break;
        case 'e':
            mvprintw(y_axis-2, 3, "For save press %c again: ", ch);
            if (getch() != ch) break;
            set_timestamp(&time3, 4, outstr1);
            move(y_axis-2, 1);
            clrtoeol();
            break;
        case 'f':
            mvprintw(y_axis-2, 3, "For save press %c again: ", ch);
            if (getch() != ch) break;
            set_timestamp(&time4, 4, outstr1);
            move(y_axis-2, 1);
            clrtoeol();
            break;
        
        default:
            break;
        }
        ch = getch();
    }
    
    attroff(COLOR_PAIR(2) | A_STANDOUT);

	refresh();

    getch();
    endwin();

    return 0;
}

void set_timestamp(Field *f, int color_pair_num, char* time) {
    attron(COLOR_PAIR(color_pair_num) | A_STANDOUT);
    mvprintw(f->y_ax, f->x_ax, "%s", time);
    attroff(COLOR_PAIR(color_pair_num) | A_STANDOUT);
}

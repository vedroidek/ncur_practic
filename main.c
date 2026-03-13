#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <time.h>
#include <ncurses.h>
#include "fields.h"
#define WIDTH 48
#define HEIGHT 24


void* timestamp();
int set_timestamp(Field_time *f, int color_pair_num);
int print_date(Field_time *f);
void print_border();
void print_labels(Field_headers *f);


int main(void) {
    char* labels[4] = {"ARRIVED", "HOSPIT ", "ENDHOSP", " FREE  "};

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

    int coordsXHead1 = 3;
    int coordsXHead2 = 15;
    int coordsXHead3 = 27;
    int coordsXHead4 = 39;

    Field_time curr_date = {0, 10, 0};

	Field_headers head1 = {3, coordsXHead1, labels[0], 0};
    Field_headers head2 = {3, coordsXHead2, labels[1], 0};
    Field_headers head3 = {3, coordsXHead3, labels[2], 0};
    Field_headers head4 = {3, coordsXHead4, labels[3], 0};

    Field_time time1 = {4, coordsXHead1, 0};
    Field_time time2 = {4, coordsXHead2, 0};
    Field_time time3 = {4, coordsXHead3, 0};
    Field_time time4 = {4, coordsXHead4, 0};

    void* fieldsHeaderdsArr[4] = {&head1, &head2, &head3, &head4};

    print_border();
    print_date(&curr_date);
    for (int i=0; i<4; i++, print_labels(fieldsHeaderdsArr[i]));

    attron(COLOR_PAIR(2) | A_STANDOUT);
    mvprintw(y_axis-6, 3, "Specify the input field: ");
    char ch;
    do {
        switch (ch) {
            case 'a':
                set_timestamp(&time1, 3);
                break;
            case 'h':
                set_timestamp(&time2, 3);
                break;
            case 'e':
                set_timestamp(&time3, 3);
                break;
            case 'f':
                set_timestamp(&time4, 3);
                break;
            
            default:
                break;
        }
        move(y_axis-5, 3);
        clrtoeol();
        if (ch == 'q' && time1.is_set && !time4.is_set) {
            mvprintw(y_axis - 1, x_axis - 20, "Timeend is doesnt set.");
        }
    } while ((ch=getch()) != 'q');

    attroff(COLOR_PAIR(2) | A_STANDOUT);

	refresh();
    endwin();

    return 0;
}

int set_timestamp(Field_time *f, int color_pair_num) {
    char t[8];
    strftime(t, sizeof(t), " %H:%M ", timestamp());

    attron(COLOR_PAIR(color_pair_num) | A_STANDOUT);
    mvprintw(f->y_ax, f->x_ax, "%s", t);
    attroff(COLOR_PAIR(color_pair_num) | A_STANDOUT);

    f->is_set = 1;

    return 1;
}

void print_border() {
    attron(COLOR_PAIR(3));
    box(stdscr, 0, 0); // borders
    attroff(COLOR_PAIR(3));
}

int print_date(Field_time *f) {
    char t[20];
    strftime(t, sizeof(t), " %A %d.%m.%Y ", timestamp());
    attron(COLOR_PAIR(2) | A_BOLD);
    mvprintw(f->y_ax, f->x_ax, "%s", t);
    attroff(COLOR_PAIR(2) | A_BOLD);

    return 1;
}

void print_labels(Field_headers *f) {
    attron(COLOR_PAIR(1) | A_BOLD);
    mvprintw(f->y_ax, f->x_ax, "%s", f->content);
	attroff(COLOR_PAIR(1) | A_BOLD);
}

void* timestamp() {
    time_t t = time(NULL);
    struct tm *tmp;
    tmp = localtime(&t);

    return tmp;
}

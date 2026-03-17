#include <stdlib.h>
#include <time.h>
#include "init.c"
#include "fields.h"
#define WIDTH 48
#define HEIGHT 24


typedef enum {
    COLOR_HEADER = 1,
    COLOR_DATE = 2,
    COLOR_TIMESTAMP = 3,
    COLOR_BORDER = 4,
    COLOR_STATUSLINE = 5
} ColorPairs;


struct tm* timestamp();
void set_timestamp(Field_time *f, int color_pair_num);
void print_date(Field_time *f);
void print_border();
void print_labels(Field_headers *f);
void statusline(uint8_t* y, int x, char* info);


int main(void) {
    const char* labels[4] = {"ARRIVED", "HOSPIT ", "ENDHOSP", " FREE  "};
    const uint8_t headers_x[4] = {3, 15, 27, 39};

    uint8_t y_axis;

#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
    uint8_t x_axis;

    getmaxyx(stdscr, y_axis, x_axis);

	if (!has_colors()) {
		endwin();
		fprintf(stderr, "Your terminal does not support color\n");
		return 1;
	} else
		start_color();

    WINDOW* sw = subwin(stdscr, 10, x_axis-6, 12, 3);
    box(sw, 0, 0);
    wrefresh(sw);


    init_pair(COLOR_HEADER, 7, 4); // white on blue
    init_pair(COLOR_DATE, 2, 0); // green on black
    init_pair(COLOR_TIMESTAMP, 3, 0); // black on yellow
    init_pair(COLOR_BORDER, 3, 6); // yellow on black
    init_pair(COLOR_STATUSLINE, 1, 2); // red on green

    Field_time curr_date = {0, 10, 0};

	Field_headers head1 = {3, headers_x[0], labels[0], 0};
    Field_headers head2 = {3, headers_x[1], labels[1], 0};
    Field_headers head3 = {3, headers_x[2], labels[2], 0};
    Field_headers head4 = {3, headers_x[3], labels[3], 0};

    Field_time time1 = {4, headers_x[0], 0};
    Field_time time2 = {4, headers_x[1], 0};
    Field_time time3 = {4, headers_x[2], 0};
    Field_time time4 = {4, headers_x[3], 0};

    void* fieldsHeaderdsArr[4] = {&head1, &head2, &head3, &head4};

    print_border();
    print_date(&curr_date);
    for (int i=0; i<4; print_labels(fieldsHeaderdsArr[i]), i++);

    refresh();

    attron(COLOR_PAIR(2) | A_STANDOUT);
    int ch;
    while ((ch=getch()) != 'q') {
        switch (ch) {
            case 'a':
                set_timestamp(&time1, COLOR_TIMESTAMP);
                statusline(&y_axis, 1, "Arrieved is set.");
                break;
            case 'h':
                set_timestamp(&time2, COLOR_TIMESTAMP);
                break;
            case 'e':
                set_timestamp(&time3, COLOR_TIMESTAMP);
                break;
            case 'f':
                set_timestamp(&time4, COLOR_TIMESTAMP);
                break;
            default:
                break;
        }
        refresh();
    }

    attroff(COLOR_PAIR(2) | A_STANDOUT);

    return 0;
}

void set_timestamp(Field_time *f, int color_pair_num) {
    char t[8];
    strftime(t, sizeof(t), " %H:%M ", timestamp());

    attron(COLOR_PAIR(color_pair_num) | A_STANDOUT);
    mvprintw(f->y_ax, f->x_ax, "%s", t);
    attroff(COLOR_PAIR(color_pair_num) | A_STANDOUT);

    f->is_set = 1;
}

void print_border() {
    attron(COLOR_PAIR(3));
    box(stdscr, 0, 0); // borders
    attroff(COLOR_PAIR(3));
}

void print_date(Field_time *f) {
    char t[20];
    strftime(t, sizeof(t), " %A %d.%m.%Y ", timestamp());
    attron(COLOR_PAIR(2) | A_BOLD);
    mvprintw(f->y_ax, f->x_ax, "%s", t);
    attroff(COLOR_PAIR(2) | A_BOLD);
}

void print_labels(Field_headers *f) {
    attron(COLOR_PAIR(1) | A_BOLD);
    mvprintw(f->y_ax, f->x_ax, "%s", f->content);
	attroff(COLOR_PAIR(1) | A_BOLD);
}

struct tm* timestamp() {
    time_t t = time(NULL);
    struct tm *tmp;
    tmp = localtime(&t);

    return tmp;
}

void statusline(uint8_t* y, int x, char* info) {
    Field_headers state_line = {*y-2, x, info, 0};
    attron(COLOR_PAIR(COLOR_STATUSLINE) | A_ITALIC);
    mvprintw(state_line.y_ax, state_line.x_ax, state_line.content, 1);
    attroff(COLOR_PAIR(COLOR_STATUSLINE) | A_ITALIC);
}


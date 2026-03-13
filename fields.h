#ifndef _FIELD_H_
#define _FIELD_H_

typedef struct {
	int y_ax;
	int x_ax;
	char *content;
	int is_set;
} Field_headers;

typedef struct {
	int y_ax;
	int x_ax;
	int is_set;
} Field_time;

#endif /* _FIELD_H_ */
#include <stdint.h>
#ifndef FIELD_H_
#define FIELD_H_

typedef struct {
	uint8_t y_ax;
	uint8_t x_ax;
	const char *content;
	uint8_t is_set;
} Field_headers;

typedef struct {
	uint8_t y_ax;
	uint8_t x_ax;
	uint8_t is_set;
} Field_time;

#endif /* FIELD_H_ */

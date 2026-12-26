#ifndef APP_EVENTS_H
#define APP_EVENTS_H

#include <stdint.h>

enum event_type {
    EV_TICK,            // system tick event
	EV_TOO_SHORT,       // button events
	EV_TOO_LONG,
	EV_BUTTON_CLICK,
    EV_BUTTON_LONGPRESS
};

struct event {
    enum event_type type;
    uint32_t value;
};

#endif
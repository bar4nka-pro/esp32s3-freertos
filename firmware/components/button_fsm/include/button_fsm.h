// BUTTON FINITE STATE MACHINE

#ifndef BUTTON_FSM_H
#define BUTTON_FSM_H

#include <stdint.h>
#include <stdbool.h>

typedef enum button_event {
    BUTTON_EVT_NONE,
    BUTTON_EVT_CLICKED,
    BUTTON_EVT_LONG_PRESSED
} button_event_t;

typedef struct button_fsm {
    uint32_t debounce_ms; 
    uint32_t long_press_ms;
    uint32_t pressed_at_ms;
    uint32_t changed_at_ms;
    bool last_raw;              // last raw button state
    bool stable_pressed;        // proved stable button state
    bool long_sent;             // long press event sent
} button_fsm_t;

void button_fsm_init(button_fsm_t *fsm, const uint32_t debounce_ms, const uint32_t long_press_ms);

button_event_t button_fsm_update(button_fsm_t *fsm, bool button_pressed, uint32_t current_time);

#endif
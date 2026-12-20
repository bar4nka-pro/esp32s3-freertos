#include "button_fsm.h"


void button_fsm_init(button_fsm_t *fsm, const uint32_t debounce_ms, const uint32_t long_press_ms)
{
    fsm->debounce_ms = debounce_ms;
    fsm->long_press_ms = long_press_ms;
    fsm->pressed_at_ms = 0;
    fsm->changed_at_ms = 0;
    fsm->last_raw = false;
    fsm->stable_pressed = false;
    fsm->long_sent = false;
}

button_event_t button_fsm_update(button_fsm_t *fsm, bool button_pressed, uint32_t current_time)
{
    if (button_pressed != fsm->last_raw) {
        fsm->changed_at_ms = current_time;
        fsm->last_raw = button_pressed;
    }
    if (button_pressed != fsm->stable_pressed 
        && (current_time - fsm->changed_at_ms) >= fsm->debounce_ms) {
            fsm->stable_pressed = button_pressed;
            if (fsm->stable_pressed) {
                fsm->pressed_at_ms = current_time;
                fsm->long_sent = false;
            } else {
                if (!fsm->long_sent) {
                    return BUTTON_EVT_CLICKED;
                }
            }
    }
    if (fsm->stable_pressed && !fsm->long_sent 
        && (current_time - fsm->pressed_at_ms) >= fsm->long_press_ms
        && button_pressed) {
            fsm->long_sent = true;
            return BUTTON_EVT_LONG_PRESSED;
    }
    return BUTTON_EVT_NONE;
 }
#ifndef INPUT_H
#define INPUT_H

#include <linux/input.h>

int input_open_keyboard(void);
void input_close_keyboard(int fd);
int input_read_event(int fd, struct input_event *event);

#endif

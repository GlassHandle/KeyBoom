#include "input.h"
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
int input_open_keyboard(void){
    const char *device ="/dev/input/by-id/usb-ITE_Tech._Inc._ITE_Device_8176_-event-kbd";
    int fd=open(device,O_RDONLY|O_NONBLOCK);
    if (fd<0) {
        perror("Failed to open keyboard");
        return -1;
    }
    return fd;
}

void input_close_keyboard(int fd) {
    if (fd>=0)
        close(fd);
}

int input_read_event(int fd,struct input_event *event) {
    ssize_t bytes=read(fd, event, sizeof(*event));
    if (bytes!=sizeof(*event))
        return -1;
    return 0;
}

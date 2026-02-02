#ifndef SPOT_CHAR_DEV_IOCTL_H
#define SPOT_CHAR_DEV_IOCTL_H

struct spot_char_device {

    int serial;
    char devicename[64];
};

#define WR_VALUE _IOW('a', 'a', int *)
#define RD_VALUE _IOR('b', 'b', int *)
#define SETDEVINFO _IOW('c', 'c', struct spot_char_device *)

#endif
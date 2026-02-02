#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include "../../include/spot_char_dev_ioctl.h"

int main(int argc, char **argv)
{

    if (argc < 2) {
        printf("Need to provide device file. Exiting. \n");
        return 0;
    }

    int fd;

    
    fd = open(argv[1], O_RDWR);
    if(fd < 0){
        perror("error when opening file");
        return fd;
    }

    int value, new_value;
    ioctl(fd, RD_VALUE, &value);
    printf("value read from kernel module is %d\n", value);

    value = 100;
    ioctl(fd, WR_VALUE, &value);
    /* read the new value */
    ioctl(fd, RD_VALUE, &new_value);
    printf("new value read from kernel module is %d\n", new_value);
    
    struct spot_char_device devinfo = {123456, "spot_character_device"};
    ioctl(fd, SETDEVINFO, &devinfo);
    


    close(fd);

    /* Normal Open calls with different flags */
    /*

    fd = open(argv[1], O_RDONLY);
    if(fd < 0){
        perror("error when opening file");
        return fd;
    }

    close(fd);

    fd = open(argv[1], O_RDONLY | O_SYNC);
    if(fd < 0){
        perror("error when opening file");
        return fd;
    }

    close(fd);

    fd = open(argv[1], O_WRONLY | O_NONBLOCK);
    if(fd < 0){
        perror("error when opening file");
        return fd;
    }

    close(fd);
*/
    return 0;
}

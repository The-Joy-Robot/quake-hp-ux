#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/audio.h>


#define RATE            11025
#define BEEP_DURATION   4
#define HALF_WAVE       12        /* 11025 / (12 + 12) = 460Hz */
#define VOLUME          20000

short sound[RATE * BEEP_DURATION];

int main(void) {
    int fd, i;
    
    fd = open("/dev/audio", O_WRONLY);
    if (fd < 0) {
        perror("open /dev/audio");
        return 1;
    }

    ioctl(fd, AUDIO_SET_DATA_FORMAT, AUDIO_FORMAT_LINEAR16BIT);
    ioctl(fd, AUDIO_SET_SAMPLE_RATE, RATE);
    ioctl(fd, AUDIO_SET_CHANNELS, 1);
    ioctl(fd, AUDIO_SET_OUTPUT, AUDIO_OUT_SPEAKER);

    for (i=0; i < RATE * BEEP_DURATION; i++) {
        if ((i / HALF_WAVE) % 2 == 0) {
            sound[i] = VOLUME;
        } else {
            sound[i] = -VOLUME;
        }
    }

    write(fd, sound, sizeof(sound));
    ioctl(fd, AUDIO_DRAIN);

    return 0;
}

/* cc -Ae tone.c -lm -o tone */
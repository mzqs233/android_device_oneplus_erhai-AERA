// Copyright (C) 2026 AERA Recovery Project contributors
// SPDX-License-Identifier: Apache-2.0
//
// Rotates portrait Novatek NT36536 touchscreen events (2400x3392) via EVIOCGRAB + /dev/uinput
// so they align 1:1 with the OnePlus Pad 2 Pro's native 3392x2400 landscape DRM panel.

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/input.h>
#include <linux/uinput.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

#define MAX_SLOTS 16

static volatile sig_atomic_t g_stop = 0;

static void on_sig(int sig) {
    (void)sig;
    g_stop = 1;
}

static int find_touchpanel(char *out_path, size_t out_sz) {
    DIR *dir = opendir("/dev/input");
    if (!dir) return -1;
    struct dirent *de;
    while ((de = readdir(dir)) != NULL) {
        if (strncmp(de->d_name, "event", 5) != 0) continue;
        char path[64];
        snprintf(path, sizeof(path), "/dev/input/%s", de->d_name);
        int fd = open(path, O_RDONLY);
        if (fd < 0) continue;
        char name[128] = {0};
        if (ioctl(fd, EVIOCGNAME(sizeof(name) - 1), name) >= 0) {
            if (strcmp(name, "touchpanel") == 0) {
                close(fd);
                closedir(dir);
                snprintf(out_path, out_sz, "%s", path);
                return 0;
            }
        }
        close(fd);
    }
    closedir(dir);
    return -1;
}

static int setup_uinput(int src_fd, struct input_absinfo *xi, struct input_absinfo *yi, int rot) {
    int ufd = open("/dev/uinput", O_WRONLY | O_NONBLOCK);
    if (ufd < 0) {
        perror("open /dev/uinput");
        return -1;
    }

    ioctl(ufd, UI_SET_EVBIT, EV_KEY);
    ioctl(ufd, UI_SET_EVBIT, EV_ABS);
    ioctl(ufd, UI_SET_EVBIT, EV_SYN);
    ioctl(ufd, UI_SET_KEYBIT, BTN_TOUCH);
    ioctl(ufd, UI_SET_KEYBIT, BTN_TOOL_FINGER);
    ioctl(ufd, UI_SET_PROPBIT, INPUT_PROP_DIRECT);

    int abs_codes[] = {
        ABS_MT_SLOT,
        ABS_MT_TRACKING_ID,
        ABS_MT_POSITION_X,
        ABS_MT_POSITION_Y,
        ABS_MT_TOUCH_MAJOR,
        ABS_MT_WIDTH_MAJOR,
        ABS_MT_PRESSURE,
        ABS_MT_TOOL_TYPE,
    };

    struct uinput_abs_setup abs_setup;
    for (size_t i = 0; i < sizeof(abs_codes) / sizeof(abs_codes[0]); i++) {
        int code = abs_codes[i];
        struct input_absinfo info;
        memset(&info, 0, sizeof(info));
        if (ioctl(src_fd, EVIOCGABS(code), &info) < 0) continue;

        ioctl(ufd, UI_SET_ABSBIT, code);
        memset(&abs_setup, 0, sizeof(abs_setup));
        abs_setup.code = code;
        abs_setup.absinfo = info;

        if (rot == 90 || rot == 270) {
            if (code == ABS_MT_POSITION_X) {
                abs_setup.absinfo.minimum = 0;
                abs_setup.absinfo.maximum = yi->maximum - yi->minimum;
            } else if (code == ABS_MT_POSITION_Y) {
                abs_setup.absinfo.minimum = 0;
                abs_setup.absinfo.maximum = xi->maximum - xi->minimum;
            }
        }
        ioctl(ufd, UI_ABS_SETUP, &abs_setup);
    }

    struct uinput_setup usetup;
    memset(&usetup, 0, sizeof(usetup));
    usetup.id.bustype = BUS_VIRTUAL;
    usetup.id.vendor = 0x22d9;
    usetup.id.product = 0x2413;
    usetup.id.version = 1;
    snprintf(usetup.name, UINPUT_MAX_NAME_SIZE, "touchpanel_landscape");

    if (ioctl(ufd, UI_DEV_SETUP, &usetup) < 0) {
        perror("UI_DEV_SETUP");
        close(ufd);
        return -1;
    }
    if (ioctl(ufd, UI_DEV_CREATE) < 0) {
        perror("UI_DEV_CREATE");
        close(ufd);
        return -1;
    }
    return ufd;
}

static void emit(int ufd, uint16_t type, uint16_t code, int32_t value) {
    struct input_event ev;
    memset(&ev, 0, sizeof(ev));
    ev.type = type;
    ev.code = code;
    ev.value = value;
    (void)write(ufd, &ev, sizeof(ev));
}

int main(int argc, char **argv) {
    int rot = 270;
    if (argc >= 2) {
        rot = atoi(argv[1]);
    }
    signal(SIGINT, on_sig);
    signal(SIGTERM, on_sig);

    char dev_path[64] = {0};
    for (int i = 0; i < 100 && !g_stop; i++) {
        if (find_touchpanel(dev_path, sizeof(dev_path)) == 0) break;
        usleep(100000);
    }
    if (dev_path[0] == '\0') {
        fprintf(stderr, "aera-touch-rotator: touchpanel not found\n");
        return 1;
    }

    int src_fd = open(dev_path, O_RDONLY);
    if (src_fd < 0) {
        perror("open touchpanel");
        return 1;
    }

    struct input_absinfo xi, yi;
    if (ioctl(src_fd, EVIOCGABS(ABS_MT_POSITION_X), &xi) < 0 ||
        ioctl(src_fd, EVIOCGABS(ABS_MT_POSITION_Y), &yi) < 0) {
        perror("EVIOCGABS");
        close(src_fd);
        return 1;
    }

    int ufd = setup_uinput(src_fd, &xi, &yi, rot);
    if (ufd < 0) {
        close(src_fd);
        return 1;
    }

    if (ioctl(src_fd, EVIOCGRAB, 1) < 0) {
        perror("EVIOCGRAB");
        ioctl(ufd, UI_DEV_DESTROY);
        close(ufd);
        close(src_fd);
        return 1;
    }

    int cur_slot = 0;
    int slot_x[MAX_SLOTS];
    int slot_y[MAX_SLOTS];
    int slot_dirty[MAX_SLOTS];
    for (int i = 0; i < MAX_SLOTS; i++) {
        slot_x[i] = 0;
        slot_y[i] = 0;
        slot_dirty[i] = 0;
    }

    int max_x = xi.maximum - xi.minimum;
    int max_y = yi.maximum - yi.minimum;

    struct input_event ev;
    while (!g_stop) {
        ssize_t n = read(src_fd, &ev, sizeof(ev));
        if (n < (ssize_t)sizeof(ev)) {
            if (errno == EINTR) continue;
            break;
        }

        if (ev.type == EV_ABS) {
            if (ev.code == ABS_MT_SLOT) {
                if (ev.value >= 0 && ev.value < MAX_SLOTS) {
                    cur_slot = ev.value;
                }
                emit(ufd, EV_ABS, ABS_MT_SLOT, cur_slot);
            } else if (ev.code == ABS_MT_POSITION_X) {
                slot_x[cur_slot] = ev.value - xi.minimum;
                slot_dirty[cur_slot] = 1;
            } else if (ev.code == ABS_MT_POSITION_Y) {
                slot_y[cur_slot] = ev.value - yi.minimum;
                slot_dirty[cur_slot] = 1;
            } else {
                emit(ufd, ev.type, ev.code, ev.value);
            }
        } else if (ev.type == EV_SYN && ev.code == SYN_REPORT) {
            // Flush transformed X/Y for every dirty slot before SYN_REPORT
            int saved_slot = cur_slot;
            for (int s = 0; s < MAX_SLOTS; s++) {
                if (!slot_dirty[s]) continue;
                slot_dirty[s] = 0;
                if (s != saved_slot) emit(ufd, EV_ABS, ABS_MT_SLOT, s);
                int x = slot_x[s];
                int y = slot_y[s];
                int nx = x, ny = y;
                if (rot == 270) {
                    nx = y;
                    ny = max_x - x;
                } else if (rot == 90) {
                    nx = max_y - y;
                    ny = x;
                } else if (rot == 180) {
                    nx = max_x - x;
                    ny = max_y - y;
                }
                emit(ufd, EV_ABS, ABS_MT_POSITION_X, nx);
                emit(ufd, EV_ABS, ABS_MT_POSITION_Y, ny);
                if (s != saved_slot) emit(ufd, EV_ABS, ABS_MT_SLOT, saved_slot);
            }
            emit(ufd, EV_SYN, SYN_REPORT, 0);
        } else if (ev.type == EV_KEY) {
            emit(ufd, ev.type, ev.code, ev.value);
        }
    }

    ioctl(src_fd, EVIOCGRAB, 0);
    ioctl(ufd, UI_DEV_DESTROY);
    close(ufd);
    close(src_fd);
    return 0;
}

/* RKO (23/10/26 16:21) — T7.4: mando falso por uinput para probar altas y bajas de SDL sin desenchufar nada (tools/mando/conexion.sh).
 * uso: uifake T1 T2 [T3 T4 …]  → crea el mando en T1 s, lo quita en T2 s, lo vuelve a crear en T3… (desde el arranque).
 * VID:PID 1209:5c04 (pid.codes, pruebas), nombre «scon4 mando uinput». Pulsa BTN_SOUTH 0,5 s tras cada alta. */
#include <fcntl.h>
#include <linux/uinput.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <time.h>
#include <unistd.h>

static double ahora(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec / 1e9;
}
static void esperar_hasta(double t0, double t) {
    double d = t0 + t - ahora();
    if (d > 0) usleep((useconds_t)(d * 1e6));
}
static void ev(int fd, int type, int code, int val) {
    struct input_event e;
    memset(&e, 0, sizeof e);
    e.type = type, e.code = code, e.value = val;
    if (write(fd, &e, sizeof e) != sizeof e) perror("write");
}
static int crear(void) {
    static const int botones[] = {BTN_SOUTH, BTN_EAST, BTN_NORTH, BTN_WEST, BTN_TL, BTN_TR, BTN_SELECT, BTN_START, BTN_MODE, BTN_THUMBL, BTN_THUMBR};
    static const int ejes[] = {ABS_X, ABS_Y, ABS_RX, ABS_RY, ABS_Z, ABS_RZ, ABS_HAT0X, ABS_HAT0Y};
    struct uinput_setup us;
    int fd = open("/dev/uinput", O_WRONLY | O_NONBLOCK);
    if (fd < 0) { perror("/dev/uinput"); exit(1); }
    ioctl(fd, UI_SET_EVBIT, EV_KEY);
    ioctl(fd, UI_SET_EVBIT, EV_ABS);
    for (unsigned i = 0; i < sizeof botones / sizeof botones[0]; i++) ioctl(fd, UI_SET_KEYBIT, botones[i]);
    for (unsigned i = 0; i < sizeof ejes / sizeof ejes[0]; i++) {
        struct uinput_abs_setup a;
        memset(&a, 0, sizeof a);
        a.code = ejes[i];
        a.absinfo.minimum = ejes[i] >= ABS_HAT0X ? -1 : ejes[i] == ABS_Z || ejes[i] == ABS_RZ ? 0 : -32768;
        a.absinfo.maximum = ejes[i] >= ABS_HAT0X ? 1 : ejes[i] == ABS_Z || ejes[i] == ABS_RZ ? 255 : 32767;
        ioctl(fd, UI_ABS_SETUP, &a);
    }
    memset(&us, 0, sizeof us);
    us.id.bustype = BUS_USB, us.id.vendor = 0x1209, us.id.product = 0x5c04, us.id.version = 1;
    snprintf(us.name, sizeof us.name, "scon4 mando uinput");
    ioctl(fd, UI_DEV_SETUP, &us);
    if (ioctl(fd, UI_DEV_CREATE) < 0) { perror("UI_DEV_CREATE"); exit(1); }
    return fd;
}
int main(int argc, char** argv) {
    double t0 = ahora();
    int fd = -1;
    for (int i = 1; i < argc; i++) {
        esperar_hasta(t0, atof(argv[i]));
        if (i % 2) {
            fd = crear();
            fprintf(stderr, "uifake %.1f s: alta\n", ahora() - t0);
            usleep(500000);
            ev(fd, EV_KEY, BTN_SOUTH, 1), ev(fd, EV_SYN, SYN_REPORT, 0);
            usleep(200000);
            ev(fd, EV_KEY, BTN_SOUTH, 0), ev(fd, EV_SYN, SYN_REPORT, 0);
        } else {
            ioctl(fd, UI_DEV_DESTROY);
            close(fd);
            fd = -1;
            fprintf(stderr, "uifake %.1f s: baja\n", ahora() - t0);
        }
    }
    if (fd >= 0) sleep(2), ioctl(fd, UI_DEV_DESTROY), close(fd);
    return 0;
}

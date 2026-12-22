/*
 * fanctl-ui: a small native X11 slider for Raspberry Pi PWM fan control.
 *
 * This program intentionally has no libc, GTK, Qt, or web-server dependency.
 * It speaks the X11 wire protocol directly and is statically linked.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short i16;

#if defined(__aarch64__)
#define SYS_read 63
#define SYS_write 64
#define SYS_openat 56
#define SYS_close 57
#define SYS_socket 198
#define SYS_connect 203
#define SYS_ppoll 73
#define SYS_readlinkat 78
#define SYS_unlinkat 35
#define SYS_mkdirat 34
#define SYS_symlinkat 36
#define SYS_execve 221
#define SYS_geteuid 175
#define SYS_exit 93
#elif defined(__arm__)
#define SYS_read 3
#define SYS_write 4
#define SYS_openat 322
#define SYS_close 6
#define SYS_socket 281
#define SYS_connect 283
#define SYS_poll 168
#define SYS_readlinkat 327
#define SYS_unlinkat 328
#define SYS_mkdirat 323
#define SYS_symlinkat 331
#define SYS_execve 11
#define SYS_geteuid 49
#define SYS_exit 1
#endif

#define O_RDONLY 0
#define O_WRONLY 1
#define O_CREAT 64
#define O_TRUNC 512
#define AF_UNIX 1
#define SOCK_STREAM 1
#define AT_FDCWD (-100)

#ifndef FAN_PATH
#define FAN_PATH "/sys/class/thermal/cooling_device0/cur_state"
#endif
#ifndef BOOT_LEVEL_PATH
#define BOOT_LEVEL_PATH "/etc/fanctl-boot-level"
#endif
#ifndef BOOT_UNIT_PATH
#define BOOT_UNIT_PATH "/etc/systemd/system/fanctl-fan-boot.service"
#endif
#ifndef BOOT_WANTS_PATH
#define BOOT_WANTS_PATH "/etc/systemd/system/multi-user.target.wants/fanctl-fan-boot.service"
#endif
#ifndef BOOT_WANTS_DIR
#define BOOT_WANTS_DIR "/etc/systemd/system/multi-user.target.wants"
#endif

#define WIN_W 440
#define WIN_H 315
#define SLIDER_X 40
#define SLIDER_Y 145
#define SLIDER_W 360
#define SLIDER_H 12
#define SLIDER_LEFT SLIDER_X
#define SLIDER_RIGHT (SLIDER_X + SLIDER_W)

#define COLOR_BG 0xf2f5f7
#define COLOR_HEADER 0x0f172a
#define COLOR_WHITE 0xffffff
#define COLOR_TEXT 0x1e293b
#define COLOR_MUTED 0x64748b
#define COLOR_TRACK 0xcbd5e1
#define COLOR_ACCENT 0x0ea5e9
#define COLOR_CONTROL 0x334155
#define COLOR_CONTROL_HOVER 0x475569
#define COLOR_CLOSE_HOVER 0xef4444
#define COLOR_ERROR 0xdc2626
#define COLOR_SUCCESS 0x15803d

#define EXPOSURE 12
#define BUTTON_PRESS 4
#define BUTTON_RELEASE 5
#define MOTION_NOTIFY 6
#define KEY_PRESS 2
#define CONFIGURE_NOTIFY 22
#define DESTROY_NOTIFY 17

#define EVENT_KEY_PRESS (1u << 0)
#define EVENT_BUTTON_PRESS (1u << 2)
#define EVENT_BUTTON_RELEASE (1u << 3)
#define EVENT_POINTER_MOTION (1u << 6)
#define EVENT_EXPOSURE (1u << 15)
#define EVENT_STRUCTURE_NOTIFY (1u << 17)

#define CW_BACK_PIXEL (1u << 1)
#define CW_EVENT_MASK (1u << 11)
#define GC_FOREGROUND (1u << 2)
#define GC_BACKGROUND (1u << 3)
#define GC_FONT (1u << 14)

#define X_CREATE_WINDOW 1
#define X_MAP_WINDOW 8
#define X_CONFIGURE_WINDOW 12
#define X_INTERN_ATOM 16
#define X_CHANGE_PROPERTY 18
#define X_SEND_EVENT 25
#define X_OPEN_FONT 45
#define X_LIST_FONTS 49
#define X_CREATE_GC 55
#define X_CHANGE_GC 56
#define X_POLY_FILL_RECTANGLE 70
#define X_POLY_FILL_ARC 71
#define X_IMAGE_TEXT8 76

#define ATOM_WM_NAME 39
#define ATOM_WM_NORMAL_HINTS 40
#define ATOM_WM_SIZE_HINTS 41
#define ATOM_STRING 31

static long sc_read(long fd, void *buf, long count) {
#if defined(HOST_TEST)
    extern long read(int, void *, unsigned long);
    return read((int)fd, buf, (unsigned long)count);
#elif defined(__aarch64__)
    register long x0 __asm__("x0") = fd;
    register long x1 __asm__("x1") = (long)buf;
    register long x2 __asm__("x2") = count;
    register long x8 __asm__("x8") = SYS_read;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x8) : "memory");
    return x0;
#else
    register long r0 __asm__("r0") = fd;
    register long r1 __asm__("r1") = (long)buf;
    register long r2 __asm__("r2") = count;
    register long r7 __asm__("r7") = SYS_read;
    __asm__ volatile("svc #0" : "+r"(r0) : "r"(r1), "r"(r2), "r"(r7) : "memory");
    return r0;
#endif
}

static long sc_write(long fd, const void *buf, long count) {
#if defined(HOST_TEST)
    extern long write(int, const void *, unsigned long);
    return write((int)fd, buf, (unsigned long)count);
#elif defined(__aarch64__)
    register long x0 __asm__("x0") = fd;
    register long x1 __asm__("x1") = (long)buf;
    register long x2 __asm__("x2") = count;
    register long x8 __asm__("x8") = SYS_write;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x8) : "memory");
    return x0;
#else
    register long r0 __asm__("r0") = fd;
    register long r1 __asm__("r1") = (long)buf;
    register long r2 __asm__("r2") = count;
    register long r7 __asm__("r7") = SYS_write;
    __asm__ volatile("svc #0" : "+r"(r0) : "r"(r1), "r"(r2), "r"(r7) : "memory");
    return r0;
#endif
}

static long sc_openat(long dirfd, const char *path, long flags, long mode) {
#if defined(HOST_TEST)
    extern int open(const char *, int, ...);
    (void)dirfd;
    return open(path, (int)flags, (int)mode);
#elif defined(__aarch64__)
    register long x0 __asm__("x0") = dirfd;
    register long x1 __asm__("x1") = (long)path;
    register long x2 __asm__("x2") = flags;
    register long x3 __asm__("x3") = mode;
    register long x8 __asm__("x8") = SYS_openat;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x3), "r"(x8) : "memory");
    return x0;
#else
    register long r0 __asm__("r0") = dirfd;
    register long r1 __asm__("r1") = (long)path;
    register long r2 __asm__("r2") = flags;
    register long r3 __asm__("r3") = mode;
    register long r7 __asm__("r7") = SYS_openat;
    __asm__ volatile("svc #0" : "+r"(r0) : "r"(r1), "r"(r2), "r"(r3), "r"(r7) : "memory");
    return r0;
#endif
}

static long sc_close(long fd) {
#if defined(HOST_TEST)
    extern int close(int);
    return close((int)fd);
#elif defined(__aarch64__)
    register long x0 __asm__("x0") = fd;
    register long x8 __asm__("x8") = SYS_close;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x8) : "memory");
    return x0;
#else
    register long r0 __asm__("r0") = fd;
    register long r7 __asm__("r7") = SYS_close;
    __asm__ volatile("svc #0" : "+r"(r0) : "r"(r7) : "memory");
    return r0;
#endif
}

struct sockaddr_un_local {
    u16 sun_family;
    char sun_path[108];
};

struct pollfd_local {
    int fd;
    i16 events;
    i16 revents;
};

struct timespec_local {
    long tv_sec;
    long tv_nsec;
};

static long sc_socket(long domain, long type, long protocol) {
#if defined(HOST_TEST)
    extern int socket(int, int, int);
    return socket((int)domain, (int)type, (int)protocol);
#elif defined(__aarch64__)
    register long x0 __asm__("x0") = domain;
    register long x1 __asm__("x1") = type;
    register long x2 __asm__("x2") = protocol;
    register long x8 __asm__("x8") = SYS_socket;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x8) : "memory");
    return x0;
#else
    register long r0 __asm__("r0") = domain;
    register long r1 __asm__("r1") = type;
    register long r2 __asm__("r2") = protocol;
    register long r7 __asm__("r7") = SYS_socket;
    __asm__ volatile("svc #0" : "+r"(r0) : "r"(r1), "r"(r2), "r"(r7) : "memory");
    return r0;
#endif
}

static long sc_connect(long fd, const void *addr, long addrlen) {
#if defined(HOST_TEST)
    extern int connect(int, const void *, unsigned int);
    return connect((int)fd, addr, (unsigned int)addrlen);
#elif defined(__aarch64__)
    register long x0 __asm__("x0") = fd;
    register long x1 __asm__("x1") = (long)addr;
    register long x2 __asm__("x2") = addrlen;
    register long x8 __asm__("x8") = SYS_connect;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x8) : "memory");
    return x0;
#else
    register long r0 __asm__("r0") = fd;
    register long r1 __asm__("r1") = (long)addr;
    register long r2 __asm__("r2") = addrlen;
    register long r7 __asm__("r7") = SYS_connect;
    __asm__ volatile("svc #0" : "+r"(r0) : "r"(r1), "r"(r2), "r"(r7) : "memory");
    return r0;
#endif
}

static long sc_poll(struct pollfd_local *fds, long count, long timeout_ms) {
#if defined(HOST_TEST)
    extern int poll(void *, unsigned long, int);
    return poll(fds, (unsigned long)count, (int)timeout_ms);
#elif defined(__aarch64__)
    struct timespec_local timeout;
    register long x0 __asm__("x0") = (long)fds;
    register long x1 __asm__("x1") = count;
    register long x2 __asm__("x2") = (long)&timeout;
    register long x3 __asm__("x3") = 0;
    register long x8 __asm__("x8") = SYS_ppoll;
    timeout.tv_sec = timeout_ms / 1000;
    timeout.tv_nsec = (timeout_ms % 1000) * 1000000L;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x3), "r"(x8) : "memory");
    return x0;
#else
    register long r0 __asm__("r0") = (long)fds;
    register long r1 __asm__("r1") = count;
    register long r2 __asm__("r2") = timeout_ms;
    register long r7 __asm__("r7") = SYS_poll;
    __asm__ volatile("svc #0" : "+r"(r0) : "r"(r1), "r"(r2), "r"(r7) : "memory");
    return r0;
#endif
}

static long sc_readlinkat(long dirfd, const char *path, char *buf, long size) {
#if defined(HOST_TEST)
    extern long readlink(const char *, char *, unsigned long);
    (void)dirfd;
    return readlink(path, buf, (unsigned long)size);
#elif defined(__aarch64__)
    register long x0 __asm__("x0") = dirfd;
    register long x1 __asm__("x1") = (long)path;
    register long x2 __asm__("x2") = (long)buf;
    register long x3 __asm__("x3") = size;
    register long x8 __asm__("x8") = SYS_readlinkat;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x3), "r"(x8) : "memory");
    return x0;
#else
    register long r0 __asm__("r0") = dirfd;
    register long r1 __asm__("r1") = (long)path;
    register long r2 __asm__("r2") = (long)buf;
    register long r3 __asm__("r3") = size;
    register long r7 __asm__("r7") = SYS_readlinkat;
    __asm__ volatile("svc #0" : "+r"(r0) : "r"(r1), "r"(r2), "r"(r3), "r"(r7) : "memory");
    return r0;
#endif
}

static long sc_unlinkat(long dirfd, const char *path, long flags) {
#if defined(HOST_TEST)
    extern int unlinkat(int, const char *, int);
    return unlinkat((int)dirfd, path, (int)flags);
#elif defined(__aarch64__)
    register long x0 __asm__("x0") = dirfd;
    register long x1 __asm__("x1") = (long)path;
    register long x2 __asm__("x2") = flags;
    register long x8 __asm__("x8") = SYS_unlinkat;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x8) : "memory");
    return x0;
#else
    register long r0 __asm__("r0") = dirfd;
    register long r1 __asm__("r1") = (long)path;
    register long r2 __asm__("r2") = flags;
    register long r7 __asm__("r7") = SYS_unlinkat;
    __asm__ volatile("svc #0" : "+r"(r0) : "r"(r1), "r"(r2), "r"(r7) : "memory");
    return r0;
#endif
}

static long sc_mkdirat(long dirfd, const char *path, long mode) {
#if defined(HOST_TEST)
    extern int mkdirat(int, const char *, unsigned int);
    return mkdirat((int)dirfd, path, (unsigned int)mode);
#elif defined(__aarch64__)
    register long x0 __asm__("x0") = dirfd;
    register long x1 __asm__("x1") = (long)path;
    register long x2 __asm__("x2") = mode;
    register long x8 __asm__("x8") = SYS_mkdirat;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x8) : "memory");
    return x0;
#else
    register long r0 __asm__("r0") = dirfd;
    register long r1 __asm__("r1") = (long)path;
    register long r2 __asm__("r2") = mode;
    register long r7 __asm__("r7") = SYS_mkdirat;
    __asm__ volatile("svc #0" : "+r"(r0) : "r"(r1), "r"(r2), "r"(r7) : "memory");
    return r0;
#endif
}

static long sc_symlinkat(const char *target, long dirfd, const char *linkpath) {
#if defined(HOST_TEST)
    extern int symlinkat(const char *, int, const char *);
    return symlinkat(target, (int)dirfd, linkpath);
#elif defined(__aarch64__)
    register long x0 __asm__("x0") = (long)target;
    register long x1 __asm__("x1") = dirfd;
    register long x2 __asm__("x2") = (long)linkpath;
    register long x8 __asm__("x8") = SYS_symlinkat;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x8) : "memory");
    return x0;
#else
    register long r0 __asm__("r0") = (long)target;
    register long r1 __asm__("r1") = dirfd;
    register long r2 __asm__("r2") = (long)linkpath;
    register long r7 __asm__("r7") = SYS_symlinkat;
    __asm__ volatile("svc #0" : "+r"(r0) : "r"(r1), "r"(r2), "r"(r7) : "memory");
    return r0;
#endif
}

static long sc_execve(const char *path, char *const argv[], char *const envp[]) {
#if defined(HOST_TEST)
    extern int execve(const char *, char *const[], char *const[]);
    return execve(path, argv, envp);
#elif defined(__aarch64__)
    register long x0 __asm__("x0") = (long)path;
    register long x1 __asm__("x1") = (long)argv;
    register long x2 __asm__("x2") = (long)envp;
    register long x8 __asm__("x8") = SYS_execve;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x8) : "memory");
    return x0;
#else
    register long r0 __asm__("r0") = (long)path;
    register long r1 __asm__("r1") = (long)argv;
    register long r2 __asm__("r2") = (long)envp;
    register long r7 __asm__("r7") = SYS_execve;
    __asm__ volatile("svc #0" : "+r"(r0) : "r"(r1), "r"(r2), "r"(r7) : "memory");
    return r0;
#endif
}

static long sc_geteuid(void) {
#if defined(HOST_TEST)
    extern unsigned int geteuid(void);
    return (long)geteuid();
#elif defined(__aarch64__)
    register long x0 __asm__("x0");
    register long x8 __asm__("x8") = SYS_geteuid;
    __asm__ volatile("svc #0" : "=r"(x0) : "r"(x8) : "memory");
    return x0;
#else
    register long r0 __asm__("r0");
    register long r7 __asm__("r7") = SYS_geteuid;
    __asm__ volatile("svc #0" : "=r"(r0) : "r"(r7) : "memory");
    return r0;
#endif
}

static u32 str_len(const char *s) {
    u32 n = 0;
    while (s[n]) n++;
    return n;
}

static int mem_eq(const u8 *a, const u8 *b, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        if (a[i] != b[i]) return 0;
    }
    return 1;
}

static void mem_copy(u8 *dst, const u8 *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) dst[i] = src[i];
}

static void mem_zero(u8 *dst, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) dst[i] = 0;
}

static void write_all(long fd, const void *buf, u32 n) {
    const u8 *p = (const u8 *)buf;
    while (n) {
        long rc = sc_write(fd, p, n);
        if (rc <= 0) return;
        p += rc;
        n -= (u32)rc;
    }
}

static int read_exact(long fd, void *buf, u32 n) {
    u8 *p = (u8 *)buf;
    while (n) {
        long rc = sc_read(fd, p, n);
        if (rc <= 0) return 0;
        p += rc;
        n -= (u32)rc;
    }
    return 1;
}

static void print_error(const char *s) {
    write_all(2, s, str_len(s));
}

static void print_hex_byte(u8 value) {
    static const char digits[] = "0123456789abcdef";
    char text[3];
    text[0] = digits[value >> 4];
    text[1] = digits[value & 15];
    text[2] = '\n';
    write_all(2, text, 3);
}

static char *find_env(char **envp, const char *name) {
    u32 n = str_len(name);
    u32 i;
    if (!envp) return 0;
    for (i = 0; envp[i]; i++) {
        if (mem_eq((const u8 *)envp[i], (const u8 *)name, n) && envp[i][n] == '=') {
            return envp[i] + n + 1;
        }
    }
    return 0;
}

static int can_write_fan_state(void) {
    long fd = sc_openat(AT_FDCWD, FAN_PATH, O_WRONLY, 0);
    if (fd < 0) return 0;
    sc_close(fd);
    return 1;
}

static int add_assignment(char **args, int count, const char *name,
                          const char *value, char *storage, u32 capacity) {
    u32 name_len = str_len(name);
    u32 value_len;
    value_len = str_len(value);
    if (name_len + 1u + value_len + 1u > capacity) return count;
    mem_copy((u8 *)storage, (const u8 *)name, name_len);
    storage[name_len] = '=';
    mem_copy((u8 *)(storage + name_len + 1u), (const u8 *)value, value_len + 1u);
    args[count] = storage;
    return count + 1;
}

static int add_env_arg(char **args, int count, char **envp, const char *name,
                       char *storage, u32 capacity) {
    const char *value = find_env(envp, name);
    if (!value || !value[0]) return count;
    return add_assignment(args, count, name, value, storage, capacity);
}

static int create_askpass_script(char *path, u32 capacity) {
    static const char prefix[] = "/tmp/fanctl-askpass-";
    static const char suffix[] = ".sh";
    static const char script[] =
        "#!/bin/sh\n"
        "title='Fan Control authentication'\n"
        "if [ -x /usr/bin/zenity ]; then exec /usr/bin/zenity --password --title=\"$title\"; fi\n"
        "if [ -x /usr/bin/yad ]; then exec /usr/bin/yad --entry --hide-text --title=\"$title\"; fi\n"
        "if [ -x /usr/bin/kdialog ]; then exec /usr/bin/kdialog --password \"$title\"; fi\n"
        "if [ -x /usr/bin/x11-ssh-askpass ]; then exec /usr/bin/x11-ssh-askpass \"$1\"; fi\n"
        "exec /usr/bin/ssh-askpass \"$1\"\n";
    char digits[16];
    char number[16];
    u32 uid = (u32)sc_geteuid();
    u32 digit_count = 0;
    u32 prefix_len = sizeof(prefix) - 1;
    u32 suffix_len = sizeof(suffix) - 1;
    u32 i;
    long fd;
    u32 written = 0;
    u32 script_len = sizeof(script) - 1;

    do {
        digits[digit_count++] = (char)('0' + uid % 10u);
        uid /= 10u;
    } while (uid);
    for (i = 0; i < digit_count; i++) {
        number[i] = digits[digit_count - 1u - i];
    }
    if (prefix_len + digit_count + suffix_len + 1u > capacity) return 0;
    mem_copy((u8 *)path, (const u8 *)prefix, prefix_len);
    mem_copy((u8 *)(path + prefix_len), (const u8 *)number, digit_count);
    mem_copy((u8 *)(path + prefix_len + digit_count), (const u8 *)suffix, suffix_len);
    path[prefix_len + digit_count + suffix_len] = 0;

    sc_unlinkat(AT_FDCWD, path, 0);
    fd = sc_openat(AT_FDCWD, path, O_WRONLY | O_CREAT | O_TRUNC, 0700);
    if (fd < 0) return 0;
    while (written < script_len) {
        long rc = sc_write(fd, script + written, script_len - written);
        if (rc <= 0) {
            sc_close(fd);
            sc_unlinkat(AT_FDCWD, path, 0);
            return 0;
        }
        written += (u32)rc;
    }
    sc_close(fd);
    return 1;
}

static int elevate_and_restart(char **argv, char **envp) {
    char executable[512];
    char askpass_path[128];
    char askpass_arg[256];
    char display_arg[512];
    char xauthority_arg[512];
    char xdg_arg[512];
    char wayland_arg[512];
    char home_arg[512];
    char *launch_argv[14];
    long path_len;
    int count;

    path_len = sc_readlinkat(AT_FDCWD, "/proc/self/exe", executable, sizeof(executable) - 1);
    if (path_len <= 0 || path_len >= (long)sizeof(executable)) {
        if (!argv[0] || argv[0][0] != '/') return 0;
        path_len = (long)str_len(argv[0]);
        if (path_len >= (long)sizeof(executable)) return 0;
        mem_copy((u8 *)executable, (const u8 *)argv[0], (u32)path_len);
    }
    executable[path_len] = 0;

    if (!create_askpass_script(askpass_path, sizeof(askpass_path))) return 0;

    count = 0;
    launch_argv[count++] = (char *)"/usr/bin/env";
    count = add_assignment(launch_argv, count, "SUDO_ASKPASS", askpass_path,
                           askpass_arg, sizeof(askpass_arg));
    launch_argv[count++] = (char *)"/usr/bin/sudo";
    launch_argv[count++] = (char *)"-A";
    launch_argv[count++] = (char *)"/usr/bin/env";
    count = add_env_arg(launch_argv, count, envp, "DISPLAY", display_arg, sizeof(display_arg));
    count = add_env_arg(launch_argv, count, envp, "XAUTHORITY", xauthority_arg, sizeof(xauthority_arg));
    count = add_env_arg(launch_argv, count, envp, "XDG_RUNTIME_DIR", xdg_arg, sizeof(xdg_arg));
    count = add_env_arg(launch_argv, count, envp, "WAYLAND_DISPLAY", wayland_arg, sizeof(wayland_arg));
    count = add_env_arg(launch_argv, count, envp, "HOME", home_arg, sizeof(home_arg));
    launch_argv[count++] = executable;
    launch_argv[count] = 0;
    sc_execve("/usr/bin/env", launch_argv, envp);
    return 0;
}

static u16 get_u16(const u8 *p) {
    return (u16)(p[0] | ((u16)p[1] << 8));
}

static u32 get_u32(const u8 *p) {
    return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
}

static u16 get_u16_be(const u8 *p) {
    return (u16)(((u16)p[0] << 8) | p[1]);
}

static void put_u16(u8 *p, u16 v) {
    p[0] = (u8)v;
    p[1] = (u8)(v >> 8);
}

static void put_u32(u8 *p, u32 v) {
    p[0] = (u8)v;
    p[1] = (u8)(v >> 8);
    p[2] = (u8)(v >> 16);
    p[3] = (u8)(v >> 24);
}

static u32 pad4(u32 n) {
    return (n + 3u) & ~3u;
}

static long xfd = -1;
static u32 resource_base;
static u32 root_window;
static u32 root_visual;
static u8 root_depth;
static u32 app_window;
static u32 app_gc;
static u32 app_font;
static u32 wm_change_state_atom;
static int font_is_bold;

static u8 setup_buffer[32768];
static u8 xauth_buffer[4096];
static u8 font_reply_buffer[4096];
static u32 request_buffer[1024];

static int fan_level;
static int boot_level = -1;
static int boot_enabled;
static int fan_duty_percent = -1;
static int fan_rpm = -1;
static char pwm_duty_path[128];
static char fan_rpm_path[128];
static int dragging;
static int window_dragging;
static int hover_control;
static int hover_boot = -1;
static int window_x = 80;
static int window_y = 80;
static int drag_root_x;
static int drag_root_y;
static int drag_window_x;
static int drag_window_y;
static const char *status_text = "Drag or click the slider";
static u32 status_color = COLOR_MUTED;

static int read_auth_file(const char *path) {
    long fd = sc_openat(AT_FDCWD, path, O_RDONLY, 0);
    long total = 0;
    if (fd < 0) return -1;
    while ((u32)total < sizeof(xauth_buffer)) {
        long rc = sc_read(fd, xauth_buffer + total, sizeof(xauth_buffer) - (u32)total);
        if (rc < 0) {
            sc_close(fd);
            return -1;
        }
        if (rc == 0) break;
        total += rc;
    }
    sc_close(fd);
    return (int)total;
}

static int display_part_matches(const u8 *p, u32 n, u32 display_number) {
    u32 value = 0;
    u32 i;
    /* Xwayland commonly stores an empty display number for FamilyLocal. */
    if (!n) return 1;
    for (i = 0; i < n; i++) {
        if (p[i] == '.') break;
        if (p[i] < '0' || p[i] > '9') return 0;
        value = value * 10u + (u32)(p[i] - '0');
    }
    return value == display_number;
}

static int find_cookie(int xauth_len, u32 display_number, u8 *cookie, u32 *cookie_len) {
    static const u8 auth_name[] = "MIT-MAGIC-COOKIE-1";
    u32 pos = 0;
    if (xauth_len <= 0) return 0;

    while (pos + 2u <= (u32)xauth_len) {
        u16 family = get_u16_be(xauth_buffer + pos);
        u16 address_len;
        u16 number_len;
        u16 name_len;
        u16 data_len;
        const u8 *number;
        const u8 *name;
        const u8 *data;
        pos += 2;
        if (pos + 2u > (u32)xauth_len) break;
        address_len = get_u16_be(xauth_buffer + pos);
        pos += 2;
        if (pos + address_len > (u32)xauth_len) break;
        pos += address_len;
        if (pos + 2u > (u32)xauth_len) break;
        number_len = get_u16_be(xauth_buffer + pos);
        pos += 2;
        if (pos + number_len > (u32)xauth_len) break;
        number = xauth_buffer + pos;
        pos += number_len;
        if (pos + 2u > (u32)xauth_len) break;
        name_len = get_u16_be(xauth_buffer + pos);
        pos += 2;
        if (pos + name_len > (u32)xauth_len) break;
        name = xauth_buffer + pos;
        pos += name_len;
        if (pos + 2u > (u32)xauth_len) break;
        data_len = get_u16_be(xauth_buffer + pos);
        pos += 2;
        if (pos + data_len > (u32)xauth_len) break;
        data = xauth_buffer + pos;
        pos += data_len;

        if ((family == 256 || family == 65535) &&
            name_len == sizeof(auth_name) - 1 &&
            mem_eq(name, auth_name, sizeof(auth_name) - 1) &&
            display_part_matches(number, number_len, display_number) &&
            data_len <= 64) {
            mem_copy(cookie, data, data_len);
            *cookie_len = data_len;
            return 1;
        }
    }
    return 0;
}

static int get_auth_cookie(char **envp, u32 display_number, u8 *cookie, u32 *cookie_len) {
    char path[512];
    const char *explicit_path = find_env(envp, "XAUTHORITY");
    const char *home = find_env(envp, "HOME");
    int len;
    u32 n;

    *cookie_len = 0;
    if (explicit_path && explicit_path[0]) {
        n = str_len(explicit_path);
        if (n >= sizeof(path)) return 0;
        mem_copy((u8 *)path, (const u8 *)explicit_path, n);
        path[n] = 0;
    } else if (home && home[0]) {
        const char suffix[] = "/.Xauthority";
        n = str_len(home);
        if (n + sizeof(suffix) - 1 >= sizeof(path)) return 0;
        mem_copy((u8 *)path, (const u8 *)home, n);
        mem_copy((u8 *)(path + n), (const u8 *)suffix, sizeof(suffix));
    } else {
        return 0;
    }

    len = read_auth_file(path);
    if (len < 0) return 0;
    return find_cookie(len, display_number, cookie, cookie_len);
}

static u32 parse_display_number(const char *display) {
    u32 number = 0;
    u32 i = 0;
    u32 colon = 0;
    int found = 0;
    if (!display) return 0;
    while (display[i]) {
        if (display[i] == ':') {
            colon = i + 1;
            found = 1;
        }
        i++;
    }
    if (!found) return 0;
    i = colon;
    while (display[i] >= '0' && display[i] <= '9') {
        number = number * 10u + (u32)(display[i] - '0');
        i++;
    }
    return number;
}

static int connect_x11(char **envp) {
    const char *display = find_env(envp, "DISPLAY");
    u32 display_number = parse_display_number(display);
    char socket_path[108];
    const char prefix[] = "/tmp/.X11-unix/X";
    u32 n = sizeof(prefix) - 1;
    u32 digits = 0;
    u32 tmp = display_number;
    u32 i;
    struct sockaddr_un_local addr;
    u8 cookie[64];
    u32 cookie_len;
    u8 handshake[256];
    u32 hs_len;
    u32 setup_len;
    u8 *setup;
    u32 vendor_len;
    u32 formats;
    u32 screen;

    if (!display || !display[0]) {
        print_error("fanctl-ui: no DISPLAY found. Run this inside the Raspberry Pi desktop session.\n");
        return 0;
    }

    mem_copy((u8 *)socket_path, (const u8 *)prefix, n);
    do {
        digits++;
        tmp /= 10u;
    } while (tmp);
    for (i = 0; i < digits; i++) {
        socket_path[n + digits - 1u - i] = (char)('0' + (display_number % 10u));
        display_number /= 10u;
    }
    socket_path[n + digits] = 0;

    xfd = sc_socket(AF_UNIX, SOCK_STREAM, 0);
    if (xfd < 0) {
        print_error("fanctl-ui: cannot create X11 socket\n");
        return 0;
    }
    mem_zero((u8 *)&addr, sizeof(addr));
    addr.sun_family = AF_UNIX;
    mem_copy((u8 *)addr.sun_path, (const u8 *)socket_path, n + digits + 1u);
    if (sc_connect(xfd, &addr, sizeof(addr)) < 0) {
        print_error("fanctl-ui: cannot connect to X11. Is the desktop using X11/XWayland?\n");
        sc_close(xfd);
        xfd = -1;
        return 0;
    }

    get_auth_cookie(envp, parse_display_number(display), cookie, &cookie_len);
    mem_zero(handshake, sizeof(handshake));
    handshake[0] = 'l';
    put_u16(handshake + 2, 11);
    put_u16(handshake + 4, 0);
    if (cookie_len) {
        static const char auth_name[] = "MIT-MAGIC-COOKIE-1";
        u32 name_len = sizeof(auth_name) - 1;
        put_u16(handshake + 6, (u16)name_len);
        put_u16(handshake + 8, (u16)cookie_len);
        mem_copy(handshake + 12, (const u8 *)auth_name, name_len);
        mem_copy(handshake + 12 + pad4(name_len), cookie, cookie_len);
        hs_len = 12 + pad4(name_len) + pad4(cookie_len);
    } else {
        hs_len = 12;
    }
    write_all(xfd, handshake, hs_len);

    if (!read_exact(xfd, setup_buffer, 8)) {
        print_error("fanctl-ui: X11 did not return a connection setup\n");
        return 0;
    }
    setup_len = (u32)get_u16(setup_buffer + 6) * 4u;
    if (sizeof(setup_buffer) < 8u + setup_len ||
        !read_exact(xfd, setup_buffer + 8, setup_len)) {
        print_error("fanctl-ui: invalid X11 setup response\n");
        return 0;
    }
    if (setup_buffer[0] != 1) {
        u32 reason_len = setup_buffer[1];
        print_error("fanctl-ui: X11 authentication failed: ");
        if (8u + reason_len <= sizeof(setup_buffer)) {
            write_all(2, setup_buffer + 8, reason_len);
        }
        print_error("\n");
        return 0;
    }

    setup = setup_buffer + 8;
    resource_base = get_u32(setup + 4);
    vendor_len = get_u16(setup + 16);
    formats = setup[21];
    /* xConnSetup is 32 bytes; its vendor string follows immediately. */
    screen = 32u + pad4(vendor_len) + formats * 8u;
    if (screen + 40u > 8u + setup_len || setup[20] == 0) {
        print_error("fanctl-ui: X11 setup contains no screen\n");
        return 0;
    }
    root_window = get_u32(setup + screen);
    root_visual = get_u32(setup + screen + 32);
    root_depth = setup[screen + 38];

    app_window = resource_base | 1u;
    app_gc = resource_base | 2u;
    app_font = resource_base | 3u;
    return 1;
}

static u8 *request_begin(u8 opcode) {
    u8 *p = (u8 *)request_buffer;
    p[0] = opcode;
    p[1] = 0;
    put_u16(p + 2, 0);
    return p;
}

static void request_send(u32 words) {
    /* X11 request length includes the four-byte request header. */
    put_u16((u8 *)request_buffer + 2, (u16)words);
    write_all(xfd, request_buffer, words * 4u);
}

static u32 x_intern_atom(const char *name) {
    u32 len = str_len(name);
    u8 reply[32];
    u8 *p;
    if (len > 255) return 0;
    p = request_begin(X_INTERN_ATOM);
    put_u16(p + 4, (u16)len);
    mem_copy(p + 8, (const u8 *)name, len);
    mem_zero(p + 8 + len, pad4(len) - len);
    request_send((8u + pad4(len)) / 4u);
    for (;;) {
        if (!read_exact(xfd, reply, sizeof(reply))) return 0;
        if ((reply[0] & 0x7fu) == 1) return get_u32(reply + 8);
    }
}

static void x_create_window(void) {
    u8 *p = request_begin(X_CREATE_WINDOW);
    p[1] = root_depth;
    put_u32(p + 4, app_window);
    put_u32(p + 8, root_window);
    put_u16(p + 12, (u16)window_x);
    put_u16(p + 14, (u16)window_y);
    put_u16(p + 16, WIN_W);
    put_u16(p + 18, WIN_H);
    put_u16(p + 20, 0);
    put_u16(p + 22, 1);
    put_u32(p + 24, root_visual);
    put_u32(p + 28, CW_BACK_PIXEL | CW_EVENT_MASK);
    put_u32(p + 32, COLOR_BG);
    put_u32(p + 36,
            EVENT_KEY_PRESS | EVENT_BUTTON_PRESS | EVENT_BUTTON_RELEASE |
            EVENT_POINTER_MOTION | EVENT_EXPOSURE | EVENT_STRUCTURE_NOTIFY);
    request_send(10);
}

static void x_set_title(const char *title) {
    u32 len = str_len(title);
    u8 *p = request_begin(X_CHANGE_PROPERTY);
    p[1] = 0;
    put_u32(p + 4, app_window);
    put_u32(p + 8, ATOM_WM_NAME);
    put_u32(p + 12, ATOM_STRING);
    p[16] = 8;
    put_u32(p + 20, len);
    mem_copy(p + 24, (const u8 *)title, len);
    mem_zero(p + 24 + len, pad4(len) - len);
    request_send((24u + pad4(len)) / 4u);
}

static void x_set_fixed_size_hints(void) {
    u8 *p = request_begin(X_CHANGE_PROPERTY);
    p[1] = 0;
    p[17] = 0;
    p[18] = 0;
    p[19] = 0;
    put_u32(p + 4, app_window);
    put_u32(p + 8, ATOM_WM_NORMAL_HINTS);
    put_u32(p + 12, ATOM_WM_SIZE_HINTS);
    p[16] = 32;
    put_u32(p + 20, 18);
    put_u32(p + 24, 0x30); /* PMinSize | PMaxSize */
    put_u32(p + 28, 0);
    put_u32(p + 32, 0);
    put_u32(p + 36, WIN_W);
    put_u32(p + 40, WIN_H);
    put_u32(p + 44, WIN_W);
    put_u32(p + 48, WIN_H);
    put_u32(p + 52, WIN_W);
    put_u32(p + 56, WIN_H);
    mem_zero(p + 60, 36);
    request_send(24);
}

static void x_set_custom_decorations(void) {
    u32 motif_hints = x_intern_atom("_MOTIF_WM_HINTS");
    u8 *p;
    wm_change_state_atom = x_intern_atom("WM_CHANGE_STATE");
    if (!motif_hints) return;
    p = request_begin(X_CHANGE_PROPERTY);
    p[1] = 0;
    p[17] = 0;
    p[18] = 0;
    p[19] = 0;
    put_u32(p + 4, app_window);
    put_u32(p + 8, motif_hints);
    put_u32(p + 12, motif_hints);
    p[16] = 32;
    put_u32(p + 20, 5);
    put_u32(p + 24, 0x3);  /* functions + decorations */
    put_u32(p + 28, 0x2e); /* move, resize, minimize, close */
    put_u32(p + 32, 0);    /* no server-side decorations */
    put_u32(p + 36, 0);
    put_u32(p + 40, 0);
    request_send(11);
}

static void x_minimize_window(void) {
    u8 *event;
    u8 *p;
    if (!wm_change_state_atom) return;
    p = request_begin(X_SEND_EVENT);
    put_u32(p + 4, root_window);
    put_u32(p + 8, (1u << 20) | (1u << 19));
    event = p + 12;
    mem_zero(event, 32);
    event[0] = 33; /* ClientMessage */
    event[1] = 32;
    put_u32(event + 4, app_window);
    put_u32(event + 8, wm_change_state_atom);
    put_u32(event + 12, 3); /* IconicState */
    request_send(11);
}

static int x_font_exists(const char *font_name) {
    u32 len = str_len(font_name);
    u32 extra;
    u8 *p = request_begin(X_LIST_FONTS);
    put_u16(p + 4, 1);
    put_u16(p + 6, (u16)len);
    mem_copy(p + 8, (const u8 *)font_name, len);
    mem_zero(p + 8 + len, pad4(len) - len);
    request_send((8u + pad4(len)) / 4u);
    if (!read_exact(xfd, font_reply_buffer, 32)) return 0;
    if ((font_reply_buffer[0] & 0x7fu) != 1) return 0;
    extra = get_u32(font_reply_buffer + 4) * 4u;
    if (extra) {
        u8 drain[128];
        while (extra) {
            u32 chunk = extra > sizeof(drain) ? (u32)sizeof(drain) : extra;
            if (!read_exact(xfd, drain, chunk)) return 0;
            extra -= chunk;
        }
    }
    return get_u16(font_reply_buffer + 8) > 0;
}

static void x_open_font(void) {
    const char *font_name = "fixed";
    u32 len;
    u8 *p;
    font_is_bold = 0;
    if (x_font_exists("9x15bold")) {
        font_name = "9x15bold";
        font_is_bold = 1;
    } else if (x_font_exists("9x15")) {
        font_name = "9x15";
    }
    len = str_len(font_name);
    p = request_begin(X_OPEN_FONT);
    put_u32(p + 4, app_font);
    put_u16(p + 8, (u16)len);
    mem_copy(p + 12, (const u8 *)font_name, len);
    mem_zero(p + 12 + len, pad4(len) - len);
    request_send((12u + pad4(len)) / 4u);
}

static void x_create_gc(void) {
    u8 *p = request_begin(X_CREATE_GC);
    put_u32(p + 4, app_gc);
    put_u32(p + 8, app_window);
    put_u32(p + 12, GC_FOREGROUND | GC_BACKGROUND);
    put_u32(p + 16, COLOR_TEXT);
    put_u32(p + 20, COLOR_BG);
    request_send(6);

    p = request_begin(X_CHANGE_GC);
    put_u32(p + 4, app_gc);
    put_u32(p + 8, GC_FONT);
    put_u32(p + 12, app_font);
    request_send(4);
}

static void x_map_window(void) {
    u8 *p = request_begin(X_MAP_WINDOW);
    put_u32(p + 4, app_window);
    request_send(2);
}

static void x_move_window(int x, int y) {
    u8 *p = request_begin(X_CONFIGURE_WINDOW);
    put_u32(p + 4, app_window);
    put_u16(p + 8, 0x0003); /* X | Y */
    put_u16(p + 10, 0);
    put_u32(p + 12, (u32)x);
    put_u32(p + 16, (u32)y);
    request_send(5);
}

static void set_foreground(u32 color) {
    u8 *p = request_begin(X_CHANGE_GC);
    put_u32(p + 4, app_gc);
    put_u32(p + 8, GC_FOREGROUND);
    put_u32(p + 12, color);
    request_send(4);
}

static void set_background(u32 color) {
    u8 *p = request_begin(X_CHANGE_GC);
    put_u32(p + 4, app_gc);
    put_u32(p + 8, GC_BACKGROUND);
    put_u32(p + 12, color);
    request_send(4);
}

static void fill_rect(u32 color, i16 x, i16 y, u16 width, u16 height) {
    u8 *p;
    set_foreground(color);
    p = request_begin(X_POLY_FILL_RECTANGLE);
    put_u32(p + 4, app_window);
    put_u32(p + 8, app_gc);
    put_u16(p + 12, (u16)x);
    put_u16(p + 14, (u16)y);
    put_u16(p + 16, width);
    put_u16(p + 18, height);
    request_send(5);
}

static void fill_circle(u32 color, i16 x, i16 y, u16 diameter) {
    u8 *p;
    set_foreground(color);
    p = request_begin(X_POLY_FILL_ARC);
    put_u32(p + 4, app_window);
    put_u32(p + 8, app_gc);
    put_u16(p + 12, (u16)x);
    put_u16(p + 14, (u16)y);
    put_u16(p + 16, diameter);
    put_u16(p + 18, diameter);
    put_u16(p + 20, 0);
    put_u16(p + 22, 360 * 64);
    request_send(6);
}

static void draw_text(u32 color, i16 x, i16 y, const char *text) {
    u32 len = str_len(text);
    u32 passes = font_is_bold ? 1u : 2u;
    u32 pass;
    u8 *p;
    if (len > 255) len = 255;
    for (pass = 0; pass < passes; pass++) {
        set_foreground(color);
        p = request_begin(X_IMAGE_TEXT8);
        p[1] = (u8)len;
        put_u32(p + 4, app_window);
        put_u32(p + 8, app_gc);
        put_u16(p + 12, (u16)(x + (i16)pass));
        put_u16(p + 14, (u16)y);
        mem_copy(p + 16, (const u8 *)text, len);
        mem_zero(p + 16 + len, pad4(len) - len);
        request_send((16u + pad4(len)) / 4u);
    }
}

static int read_fan_level(void) {
    char buf[16];
    long fd = sc_openat(AT_FDCWD, FAN_PATH, O_RDONLY, 0);
    long n;
    long i;
    if (fd < 0) return -1;
    n = sc_read(fd, buf, sizeof(buf));
    sc_close(fd);
    if (n <= 0) return -1;
    for (i = 0; i < n; i++) {
        if (buf[i] >= '0' && buf[i] <= '4') return buf[i] - '0';
    }
    return -1;
}

static int read_text_file(const char *path, char *buf, u32 capacity) {
    long fd = sc_openat(AT_FDCWD, path, O_RDONLY, 0);
    long n;
    if (fd < 0) return -1;
    if (capacity == 0) {
        sc_close(fd);
        return -1;
    }
    n = sc_read(fd, buf, capacity - 1u);
    sc_close(fd);
    if (n <= 0) return -1;
    if ((u32)n >= capacity) n = (long)capacity - 1;
    buf[n] = 0;
    return (int)n;
}

static void append_decimal(char *dst, u32 *pos, u32 value) {
    char digits[12];
    u32 count = 0;
    do {
        digits[count++] = (char)('0' + value % 10u);
        value /= 10u;
    } while (value);
    while (count) dst[(*pos)++] = digits[--count];
}

static void make_hwmon_path(u32 index, const char *suffix, char *path, u32 capacity) {
    static const char prefix[] = "/sys/class/hwmon/hwmon";
    u32 pos = 0;
    while (prefix[pos]) {
        if (pos + 1u >= capacity) return;
        path[pos] = prefix[pos];
        pos++;
    }
    append_decimal(path, &pos, index);
    while (*suffix && pos + 1u < capacity) path[pos++] = *suffix++;
    path[pos] = 0;
}

static int name_is_pwm_fan(char *name, int len) {
    int start = 0;
    int end = len;
    while (start < end && (name[start] == ' ' || name[start] == '\n')) start++;
    while (end > start && (name[end - 1] == ' ' || name[end - 1] == '\n')) end--;
    if (end - start == 6 && mem_eq((u8 *)(name + start), (u8 *)"pwmfan", 6)) return 1;
    if (end - start == 7 && mem_eq((u8 *)(name + start), (u8 *)"pwm-fan", 7)) return 1;
    if (end - start == 7 && mem_eq((u8 *)(name + start), (u8 *)"pwm_fan", 7)) return 1;
    return 0;
}

static int path_is_readable(const char *path) {
    long fd = sc_openat(AT_FDCWD, path, O_RDONLY, 0);
    if (fd < 0) return 0;
    sc_close(fd);
    return 1;
}

static void copy_path(char *dst, const char *src) {
    u32 len = str_len(src);
    mem_copy((u8 *)dst, (const u8 *)src, len + 1u);
}

static int write_file_mode(const char *path, const char *data, u32 length, u32 mode) {
    long fd = sc_openat(AT_FDCWD, path, O_WRONLY | O_CREAT | O_TRUNC, mode);
    u32 written = 0;
    if (fd < 0) return 0;
    while (written < length) {
        long rc = sc_write(fd, data + written, length - written);
        if (rc <= 0) {
            sc_close(fd);
            return 0;
        }
        written += (u32)rc;
    }
    sc_close(fd);
    return 1;
}

static int read_boot_level(void) {
    char buf[16];
    int len = read_text_file(BOOT_LEVEL_PATH, buf, sizeof(buf));
    int i;
    if (len <= 0) return -1;
    for (i = 0; i < len; i++) {
        if (buf[i] >= '0' && buf[i] <= '4') return buf[i] - '0';
    }
    return -1;
}

static int get_self_path(char *path, u32 capacity) {
    long len = sc_readlinkat(AT_FDCWD, "/proc/self/exe", path, (long)capacity - 1);
    if (len <= 0 || (u32)len >= capacity) return 0;
    path[len] = 0;
    return 1;
}

static void append_string(char *dst, u32 *pos, u32 capacity, const char *text) {
    while (*text && *pos + 1u < capacity) dst[(*pos)++] = *text++;
    dst[*pos] = 0;
}

static int install_boot_service(int level) {
#if defined(FANCTL_NO_BOOT_INSTALL)
    (void)level;
    return 0;
#else
    static const char unit_head[] =
        "[Unit]\n"
        "Description=Apply Raspberry Pi PWM fan boot level\n"
        "After=local-fs.target systemd-modules-load.service\n"
        "\n"
        "[Service]\n"
        "Type=oneshot\n"
        "ExecStart=\"";
    static const char unit_tail[] =
        "\" --boot\n"
        "RemainAfterExit=no\n"
        "\n"
        "[Install]\n"
        "WantedBy=multi-user.target\n";
    char executable[512];
    char unit[1024];
    char level_text[2];
    u32 pos = 0;
    long fd;
    if (!path_is_readable("/run/systemd/system")) return 0;
    if (!get_self_path(executable, sizeof(executable))) return 0;
    level_text[0] = (char)('0' + level);
    level_text[1] = '\n';
    if (!write_file_mode(BOOT_LEVEL_PATH, level_text, 2, 0644)) return 0;
    append_string(unit, &pos, sizeof(unit), unit_head);
    append_string(unit, &pos, sizeof(unit), executable);
    append_string(unit, &pos, sizeof(unit), unit_tail);
    fd = sc_openat(AT_FDCWD, BOOT_UNIT_PATH, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) return 0;
    {
        u32 written = 0;
        while (written < pos) {
            long rc = sc_write(fd, unit + written, pos - written);
            if (rc <= 0) {
                sc_close(fd);
                return 0;
            }
            written += (u32)rc;
        }
    }
    sc_close(fd);
    sc_mkdirat(AT_FDCWD, BOOT_WANTS_DIR, 0755);
    sc_unlinkat(AT_FDCWD, BOOT_WANTS_PATH, 0);
    if (sc_symlinkat(BOOT_UNIT_PATH, AT_FDCWD, BOOT_WANTS_PATH) < 0) return 0;
    return 1;
#endif
}

static int capture_pwm_fan_paths(u32 index) {
    static const char *fan_suffixes[] = {
        "/fan1_input", "/fan2_input", "/fan3_input", "/fan4_input",
        "/fan5_input", "/fan6_input", "/fan7_input", "/fan8_input"
    };
    char path[128];
    u32 i;
    int found = 0;

    make_hwmon_path(index, "/pwm1", path, sizeof(path));
    if (path_is_readable(path)) {
        copy_path(pwm_duty_path, path);
        found = 1;
    }
    for (i = 0; i < sizeof(fan_suffixes) / sizeof(fan_suffixes[0]); i++) {
        make_hwmon_path(index, fan_suffixes[i], path, sizeof(path));
        if (path_is_readable(path)) {
            copy_path(fan_rpm_path, path);
            found = 1;
            break;
        }
    }
    return found;
}

static int detect_pwm_duty_path(void) {
    char name[64];
    char type[64];
    u32 i;
    int cooling_uses_pwm = 0;
    pwm_duty_path[0] = 0;
    fan_rpm_path[0] = 0;

    if (read_text_file("/sys/class/thermal/cooling_device0/type", type, sizeof(type)) > 0) {
        u32 j;
        for (j = 0; type[j] && j + 2u < sizeof(type); j++) {
            if (type[j + 1] && type[j + 2] &&
                (type[j] == 'p' || type[j] == 'P') &&
                (type[j + 1] == 'w' || type[j + 1] == 'W') &&
                (type[j + 2] == 'm' || type[j + 2] == 'M')) {
                cooling_uses_pwm = 1;
                break;
            }
        }
    }

    for (i = 0; i < 64u; i++) {
        int len;
        make_hwmon_path(i, "/name", name, sizeof(name));
        len = read_text_file(name, name, sizeof(name));
        if (len <= 0 || !name_is_pwm_fan(name, len)) continue;
        if (capture_pwm_fan_paths(i)) return 1;
    }

    if (cooling_uses_pwm) {
        for (i = 0; i < 64u; i++) {
            if (capture_pwm_fan_paths(i)) return 1;
        }
    }
    return 0;
}

static int read_measured_pwm_percent(void) {
    char buf[32];
    int len;
    int value = 0;
    int found_digit = 0;
    u32 percent = 0;
    int i;
    if (!pwm_duty_path[0]) return -1;
    len = read_text_file(pwm_duty_path, buf, sizeof(buf));
    if (len <= 0) return -1;
    for (i = 0; i < len; i++) {
        if (buf[i] >= '0' && buf[i] <= '9') {
            found_digit = 1;
            value = value * 10 + (buf[i] - '0');
            if (value > 255) value = 255;
        } else if (found_digit) {
            break;
        }
    }
    if (!found_digit) return -1;
    value = value * 100 + 127;
    while (value >= 255) {
        value -= 255;
        percent++;
    }
    return percent > 100u ? 100 : (int)percent;
}

static int read_measured_fan_rpm(void) {
    char buf[32];
    int len;
    int value = 0;
    int found_digit = 0;
    int i;
    if (!fan_rpm_path[0]) return -1;
    len = read_text_file(fan_rpm_path, buf, sizeof(buf));
    if (len <= 0) return -1;
    for (i = 0; i < len; i++) {
        if (buf[i] >= '0' && buf[i] <= '9') {
            found_digit = 1;
            value = value * 10 + (buf[i] - '0');
            if (value > 99999) return 99999;
        } else if (found_digit) {
            break;
        }
    }
    return found_digit ? value : -1;
}

static int update_measured_values(void) {
    int duty = read_measured_pwm_percent();
    int rpm = read_measured_fan_rpm();
    int changed = 0;
    if (duty != fan_duty_percent) {
        fan_duty_percent = duty;
        changed = 1;
    }
    if (rpm != fan_rpm) {
        fan_rpm = rpm;
        changed = 1;
    }
    return changed;
}

static int write_fan_level(int level) {
    char value[2];
    long fd;
    long rc;
    if (level < 0 || level > 4) return 0;
    value[0] = (char)('0' + level);
    value[1] = '\n';
    fd = sc_openat(AT_FDCWD, FAN_PATH, O_WRONLY, 0);
    if (fd < 0) return 0;
    rc = sc_write(fd, value, 2);
    sc_close(fd);
    return rc == 2;
}

static int knob_center_x(int level) {
    return SLIDER_LEFT + level * (SLIDER_RIGHT - SLIDER_LEFT) / 4;
}

static int level_from_x(int x) {
    int span = SLIDER_RIGHT - SLIDER_LEFT;
    if (x <= SLIDER_LEFT) return 0;
    if (x >= SLIDER_RIGHT) return 4;
    return ((x - SLIDER_LEFT) * 4 + span / 2) / span;
}

static void draw_seven_segment(int value) {
    static const u8 all_masks[10] = {
        0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f
    };
    const int x = 374;
    const int y = 70;
    const int w = 38;
    const int h = 66;
    const int t = 6;
    const int half = h / 2;
    u8 m = (value >= 0 && value <= 9) ? all_masks[value] : all_masks[0];
    if (m & 0x01) fill_rect(COLOR_ACCENT, x + 7, y, w - 14, t);
    if (m & 0x02) fill_rect(COLOR_ACCENT, x + w - t, y + 7, t, half - 10);
    if (m & 0x04) fill_rect(COLOR_ACCENT, x + w - t, y + half + 3, t, half - 10);
    if (m & 0x08) fill_rect(COLOR_ACCENT, x + 7, y + h - t, w - 14, t);
    if (m & 0x10) fill_rect(COLOR_ACCENT, x, y + half + 3, t, half - 10);
    if (m & 0x20) fill_rect(COLOR_ACCENT, x, y + 7, t, half - 10);
    if (m & 0x40) fill_rect(COLOR_ACCENT, x + 7, y + half - 3, w - 14, t);
}

static int control_at(int x, int y) {
    if (y < 8 || y >= 48) return 0;
    if (x >= WIN_W - 52 && x < WIN_W - 16) return 2;
    if (x >= WIN_W - 90 && x < WIN_W - 54) return 1;
    return 0;
}

static int boot_button_at(int x, int y) {
    int i;
    if (y < 251 || y > 283) return -1;
    for (i = 0; i < 5; i++) {
        int center_x = 218 + i * 40;
        if (x >= center_x - 15 && x <= center_x + 15) return i;
    }
    return -1;
}

static void draw_close_glyph(int cx, int cy) {
    int i;
    for (i = 0; i < 9; i++) {
        fill_rect(COLOR_WHITE, (i16)(cx - 4 + i), (i16)(cy - 4 + i), 2, 2);
        fill_rect(COLOR_WHITE, (i16)(cx + 4 - i), (i16)(cy - 4 + i), 2, 2);
    }
}

static void draw_titlebar_controls(void) {
    u32 minimize_bg = hover_control == 1 ? COLOR_CONTROL_HOVER : COLOR_CONTROL;
    u32 close_bg = hover_control == 2 ? COLOR_CLOSE_HOVER : COLOR_CONTROL;
    fill_circle(minimize_bg, WIN_W - 86, 14, 28);
    fill_circle(close_bg, WIN_W - 48, 14, 28);
    fill_rect(COLOR_WHITE, WIN_W - 77, 27, 10, 2);
    draw_close_glyph(WIN_W - 34, 28);
}

static void draw_boot_controls(void) {
    int i;
    fill_rect(COLOR_TRACK, 24, 237, WIN_W - 48, 1);
    draw_text(COLOR_MUTED, 24, 273, "AUTO BOOT LEVEL");
    for (i = 0; i < 5; i++) {
        int center_x = 218 + i * 40;
        int selected = boot_enabled && boot_level == i;
        int hovered = hover_boot == i;
        u32 background = selected ? COLOR_ACCENT :
                         hovered ? COLOR_CONTROL_HOVER : COLOR_TRACK;
        u32 foreground = (selected || hovered) ? COLOR_WHITE : COLOR_TEXT;
        char label[2];
        fill_circle(background, center_x - 13, 254, 26);
        label[0] = (char)('0' + i);
        label[1] = 0;
        set_background(background);
        draw_text(foreground, center_x - 4, 272, label);
        set_background(COLOR_BG);
    }
}

static void make_duty_text(char *text) {
    static const char prefix[] = "MEASURED PWM ";
    char digits[4];
    u32 duty;
    u32 count = 0;
    u32 pos;
    u32 i;

    for (i = 0; i < sizeof(prefix) - 1u; i++) {
        text[i] = prefix[i];
    }
    pos = sizeof(prefix) - 1u;
    if (fan_duty_percent < 0) {
        text[pos++] = 'N';
        text[pos++] = '/';
        text[pos++] = 'A';
        text[pos] = 0;
        return;
    }
    duty = (u32)fan_duty_percent;
    do {
        digits[count++] = (char)('0' + duty % 10u);
        duty /= 10u;
    } while (duty);
    for (i = 0; i < count; i++) {
        text[pos++] = digits[count - 1u - i];
    }
    text[pos++] = '%';
    text[pos] = 0;
}

static void make_rpm_text(char *text) {
    static const char prefix[] = "FAN SPEED ";
    char digits[8];
    u32 value;
    u32 count = 0;
    u32 pos;
    u32 i;

    for (i = 0; i < sizeof(prefix) - 1u; i++) text[i] = prefix[i];
    pos = sizeof(prefix) - 1u;
    if (fan_rpm < 0) {
        text[pos++] = 'N';
        text[pos++] = '/';
        text[pos++] = 'A';
        text[pos] = 0;
        return;
    }
    value = (u32)fan_rpm;
    do {
        digits[count++] = (char)('0' + value % 10u);
        value /= 10u;
    } while (value);
    for (i = 0; i < count; i++) text[pos++] = digits[count - 1u - i];
    text[pos++] = ' ';
    text[pos++] = 'R';
    text[pos++] = 'P';
    text[pos++] = 'M';
    text[pos] = 0;
}

static void make_boot_footer(char *text) {
    static const char enabled_prefix[] = "Boot level ";
    static const char disabled[] = "Select a boot level above";
    u32 pos = 0;
    u32 i;
    if (!boot_enabled) {
        for (i = 0; disabled[i]; i++) text[i] = disabled[i];
        text[i] = 0;
        return;
    }
    for (i = 0; i < sizeof(enabled_prefix) - 1u; i++) text[pos++] = enabled_prefix[i];
    text[pos++] = (char)('0' + boot_level);
    append_string(text, &pos, 48, " enabled");
}

static void draw_ui(void) {
    int knob_x = knob_center_x(fan_level);
    char duty_text[24];
    char rpm_text[24];
    char boot_footer[48];
    int i;
    make_duty_text(duty_text);
    make_rpm_text(rpm_text);
    make_boot_footer(boot_footer);
    fill_rect(COLOR_BG, 0, 0, WIN_W, WIN_H);
    fill_rect(COLOR_HEADER, 0, 0, WIN_W, 56);
    fill_circle(COLOR_ACCENT, 18, 19, 18);
    draw_text(COLOR_HEADER, 24, 32, "P");
    set_background(COLOR_HEADER);
    draw_text(COLOR_WHITE, 46, 35, "Pi Fan Control");
    set_background(COLOR_BG);
    draw_titlebar_controls();
    fill_rect(0x1e293b, 0, 55, WIN_W, 1);
    draw_text(COLOR_MUTED, 24, 91, "PWM FAN LEVEL");
    draw_text(COLOR_ACCENT, 24, 113, duty_text);
    draw_text(COLOR_TEXT, 24, 132, rpm_text);
    draw_seven_segment(fan_level);

    fill_rect(COLOR_TRACK, SLIDER_X, SLIDER_Y, SLIDER_W, SLIDER_H);
    if (knob_x > SLIDER_LEFT) {
        fill_rect(COLOR_ACCENT, SLIDER_LEFT, SLIDER_Y, (u16)(knob_x - SLIDER_LEFT), SLIDER_H);
    }
    fill_circle(COLOR_HEADER, (i16)(knob_x - 15), SLIDER_Y - 9, 30);
    fill_circle(COLOR_WHITE, (i16)(knob_x - 11), SLIDER_Y - 5, 22);
    fill_circle(COLOR_ACCENT, (i16)(knob_x - 5), SLIDER_Y + 1, 10);

    for (i = 0; i < 5; i++) {
        char label[2];
        int tick_x = SLIDER_LEFT + i * (SLIDER_RIGHT - SLIDER_LEFT) / 4;
        label[0] = (char)('0' + i);
        label[1] = 0;
        draw_text(i == fan_level ? COLOR_TEXT : COLOR_MUTED, (i16)(tick_x - 3), 185, label);
    }

    draw_text(status_color, 40, 219, status_text);
    draw_boot_controls();
    draw_text(boot_enabled ? COLOR_SUCCESS : COLOR_MUTED, 24, 301, boot_footer);
}

static int set_fan_level_from_ui(int level) {
    if (level < 0) level = 0;
    if (level > 4) level = 4;
    if (level == fan_level) return 0;
    fan_level = level;
    if (write_fan_level(level)) {
        status_text = "Fan level updated";
        status_color = COLOR_SUCCESS;
    } else {
        status_text = "Write failed: permission denied";
        status_color = COLOR_ERROR;
    }
    update_measured_values();
    return 1;
}

static void save_boot_level_from_ui(int level) {
    boot_level = level;
    boot_enabled = install_boot_service(level);
    if (boot_enabled) {
        status_text = "Boot level saved for next startup";
        status_color = COLOR_SUCCESS;
    } else {
        status_text = "Cannot save boot level: permission denied";
        status_color = COLOR_ERROR;
    }
}

static int slider_event_y(int y) {
    return y >= SLIDER_Y - 28 && y <= SLIDER_Y + SLIDER_H + 24;
}

static void event_loop(void) {
    u8 event[32];
    for (;;) {
        struct pollfd_local pfd;
        long poll_result;
        int x;
        int y;
        int redraw = 0;
        u8 event_type;
        pfd.fd = (int)xfd;
        pfd.events = 1; /* POLLIN */
        pfd.revents = 0;
        poll_result = sc_poll(&pfd, 1, 250);
        if (poll_result == 0) {
            if (update_measured_values()) draw_ui();
            continue;
        }
        if (poll_result < 0) {
            print_error("fanctl-ui: X11 poll failed\n");
            return;
        }
        if (!read_exact(xfd, event, sizeof(event))) {
            print_error("fanctl-ui: X11 connection closed\n");
            return;
        }
        /* The high bit marks SendEvent; Xlib normally hides it from callers. */
        event_type = event[0] & 0x7fu;
        switch (event_type) {
        case 0:
            print_error("fanctl-ui: X11 error 0x");
            print_hex_byte(event[1]);
            print_error("request 0x");
            print_hex_byte(event[10]);
            return;
        case EXPOSURE:
            redraw = 1;
            break;
        case BUTTON_PRESS:
            x = (i16)get_u16(event + 24);
            y = (i16)get_u16(event + 26);
            if (event[1] == 1 && control_at(x, y) == 2) {
                return;
            } else if (event[1] == 1 && control_at(x, y) == 1) {
                x_minimize_window();
            } else if (event[1] == 1 && y < 56) {
                window_dragging = 1;
                hover_control = 0;
                drag_root_x = (i16)get_u16(event + 20);
                drag_root_y = (i16)get_u16(event + 22);
                drag_window_x = window_x;
                drag_window_y = window_y;
            } else if (event[1] == 1 && boot_button_at(x, y) >= 0) {
                save_boot_level_from_ui(boot_button_at(x, y));
                redraw = 1;
            } else if (event[1] == 4 && fan_level < 4) {
                set_fan_level_from_ui(fan_level + 1);
                redraw = 1;
            } else if (event[1] == 5 && fan_level > 0) {
                set_fan_level_from_ui(fan_level - 1);
                redraw = 1;
            } else if (event[1] == 1 && slider_event_y(y)) {
                dragging = 1;
                set_fan_level_from_ui(level_from_x(x));
                redraw = 1;
            }
            break;
        case MOTION_NOTIFY:
            x = (i16)get_u16(event + 24);
            y = (i16)get_u16(event + 26);
            if (window_dragging) {
                int root_x = (i16)get_u16(event + 20);
                int root_y = (i16)get_u16(event + 22);
                window_x = drag_window_x + root_x - drag_root_x;
                window_y = drag_window_y + root_y - drag_root_y;
                x_move_window(window_x, window_y);
            } else if (dragging) {
                redraw = set_fan_level_from_ui(level_from_x(x));
            } else {
                int control = control_at(x, y);
                int boot = boot_button_at(x, y);
                if (control != hover_control || boot != hover_boot) {
                    hover_control = control;
                    hover_boot = boot;
                    redraw = 1;
                }
            }
            break;
        case BUTTON_RELEASE:
            window_dragging = 0;
            if (dragging) {
                x = (i16)get_u16(event + 24);
                set_fan_level_from_ui(level_from_x(x));
                dragging = 0;
                redraw = 1;
            }
            break;
        case KEY_PRESS:
            if (event[1] == 114 && fan_level < 4) {
                set_fan_level_from_ui(fan_level + 1);
                redraw = 1;
            } else if (event[1] == 113 && fan_level > 0) {
                set_fan_level_from_ui(fan_level - 1);
                redraw = 1;
            }
            break;
        case CONFIGURE_NOTIFY:
            break;
        case DESTROY_NOTIFY:
            return;
        default:
            break;
        }
        if (redraw) draw_ui();
    }
}

static int str_eq(const char *a, const char *b) {
    u32 i = 0;
    while (a[i] && b[i]) {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return a[i] == b[i];
}

static void print_usage(void) {
    static const char usage[] =
        "Usage: fanctl-ui\n"
        "\n"
        "Native slider UI for /sys/class/thermal/cooling_device0/cur_state.\n"
        "Drag the slider, click the track, use the mouse wheel, or press Left/Right.\n";
    write_all(2, usage, sizeof(usage) - 1);
}

int c_main(int argc, char **argv, char **envp) {
    if (argc > 1 && (str_eq(argv[1], "-h") || str_eq(argv[1], "--help"))) {
        print_usage();
        return 0;
    }
    if (argc > 1 && str_eq(argv[1], "--boot")) {
        int level = read_boot_level();
        if (level < 0) return 1;
        return write_fan_level(level) ? 0 : 1;
    }

    {
        int skip_elevation = 0;
#if defined(HOST_TEST) || defined(TEST_NO_ELEVATE)
        skip_elevation = find_env(envp, "FANCTL_TEST_NO_ELEVATE") != 0;
#endif
        if (!skip_elevation && sc_geteuid() != 0 && !can_write_fan_state()) {
            const char *display = find_env(envp, "DISPLAY");
            if (display && display[0]) {
                if (!elevate_and_restart(argv, envp)) {
                    print_error("fanctl-ui: automatic privilege request failed.\n");
                }
            }
        }
    }

    detect_pwm_duty_path();
    fan_duty_percent = read_measured_pwm_percent();
    fan_rpm = read_measured_fan_rpm();
    boot_level = read_boot_level();
    boot_enabled = boot_level >= 0 &&
                   path_is_readable(BOOT_UNIT_PATH) &&
                   path_is_readable(BOOT_WANTS_PATH);
    if (!boot_enabled) boot_level = -1;
    fan_level = read_fan_level();
    if (fan_level < 0) {
        fan_level = 0;
        status_text = "Cannot read fan state or permissions";
        status_color = COLOR_ERROR;
    } else {
        status_text = "Fan level loaded";
        status_color = COLOR_MUTED;
    }

    if (!connect_x11(envp)) return 1;
    x_create_window();
    x_set_title("Raspberry Pi Fan Control");
    x_set_fixed_size_hints();
    x_set_custom_decorations();
    x_open_font();
    x_create_gc();
    x_map_window();
    event_loop();
    sc_close(xfd);
    return 0;
}

#if defined(HOST_TEST)
int main(int argc, char **argv, char **envp) {
    return c_main(argc, argv, envp);
}
#endif

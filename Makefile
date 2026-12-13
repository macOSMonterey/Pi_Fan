ARCH := $(shell uname -m)
CC ?= cc
AS ?= as
LD ?= ld
STRIP ?= strip

COMMON_CFLAGS := -std=gnu11 -O2 -nostdinc -ffreestanding -fno-builtin \
	-fno-stack-protector -fno-pic -fno-pie -Wall -Wextra

ifeq ($(ARCH),aarch64)
START := src/start_aarch64.S
ARCH_CFLAGS := -march=armv8-a
else ifneq ($(filter armv6l armv7l armv8l,$(ARCH)),)
START := src/start_arm.S
ARCH_CFLAGS := -march=armv6 -marm -mfloat-abi=soft
else
$(error 请在 arm64/aarch64 或 32 位 ARM 树莓派上运行 make)
endif

.PHONY: all clean

all: fanctl-ui

fanctl-ui: src/fanctl_ui.c $(START)
	$(CC) $(COMMON_CFLAGS) $(ARCH_CFLAGS) -c src/fanctl_ui.c -o fanctl-ui.o
	$(AS) -o fanctl-ui-start.o $(START)
	$(LD) -static -z noexecstack --build-id=none -e _start \
		-o $@ fanctl-ui-start.o fanctl-ui.o
	$(STRIP) --strip-all $@
	rm -f fanctl-ui.o fanctl-ui-start.o

clean:
	rm -f fanctl-ui fanctl-ui.o fanctl-ui-start.o

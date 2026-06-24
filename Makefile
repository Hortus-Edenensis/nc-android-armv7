PROG ?= nc
BUILD_DIR ?= build

SRCS = \
	src/netcat.c \
	src/atomicio.c \
	src/socks.c \
	compat/compat.c \
	compat/readpassphrase.c \
	compat/tls_stub.c

OBJS = $(patsubst %.c,$(BUILD_DIR)/%.o,$(SRCS))

CPPFLAGS += -Icompat -Icompat/include -Isrc -include compat/compat.h
CFLAGS ?= -O2 -g
CFLAGS += -std=c99 -Wall -Wextra -Wno-unused-parameter -Wno-unused-variable
LDFLAGS +=

.PHONY: all clean test android package-release

all: $(BUILD_DIR)/$(PROG)

$(BUILD_DIR)/$(PROG): $(OBJS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(OBJS) $(LDLIBS)

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

test: all
	tests/smoke.sh $(BUILD_DIR)/$(PROG)

android:
	scripts/build_android_armv7.sh

package-release:
	scripts/package_release.sh

clean:
	rm -rf build dist/*.tar.gz dist/SHA256SUMS dist/nc-android-armv7

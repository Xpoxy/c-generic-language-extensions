CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -fPIC
AR      = ar
ARFLAGS = rcs

SRC =   any.c \
        optional.c \
        string.c \
        collections/vector.c \
        math/vec2.c \
        math/vec3.c

OBJ = $(SRC:.c=.o)

LIB_STATIC = libcgenlangext.a
LIB_SHARED = libcgenlangext.so

all: $(LIB_STATIC) $(LIB_SHARED)

$(LIB_STATIC): $(OBJ)
	$(AR) $(ARFLAGS) $@ $^

$(LIB_SHARED): $(OBJ)
	$(CC) -shared -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	find . -name "*.o" -delete
	rm -f $(LIB_STATIC) $(LIB_SHARED)

.PHONY: all clean

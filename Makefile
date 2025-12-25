 
AR      := ar
CFLAGS  := -Wall -O2 -g
TARGET  := libico.a

SRCS    := src/ico_decode.c src/ico_encode.c
OBJS    := $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(AR) rcs $@ $(OBJS)

%.o: %.c src/ico.h src/ico_structs.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean

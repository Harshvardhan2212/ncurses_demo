CC := gcc
CFLAGS := -Wall -Wextra  -pedantic -g -O0
LDFLAGS := 
LDLIBS := -lncurses
TARGET := app
SRCS := $(wildcard *.c)
OBJS := $(SRCS:.c=.o)


.PHONY: all clean run

all:$(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

%.o:%.c
	$(CC) $(CFLAGS) -c -o $@ $<

run:$(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(OBJS)

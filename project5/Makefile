CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -I/usr/local/opt/sqlite/include
LDFLAGS = -L/usr/local/opt/sqlite/lib -lsqlite3
TARGET = hospital_app
SRCS = src/main.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
$(CC) -o $(TARGET) $(OBJS) $(LDFLAGS)

%.o: %.c
$(CC) $(CFLAGS) -c $< -o $@

clean:
rm -f $(OBJS) $(TARGET)

run: $(TARGET)
./$(TARGET)

.PHONY: all clean run

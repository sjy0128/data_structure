CC = gcc

DIRS = ./ $(wildcard */)

DBG_FLAGS = -g -Wall -Wextra
INC_FLAGS = $(patsubst %/, -I%, $(DIRS))

CFLAGS = $(DBG_FLAGS) $(INC_FLAGS)

SRCS = $(foreach DIR, $(DIRS), $(wildcard $(DIR)*.c))
OBJS = $(SRCS:.c=.o)
TARGET = program

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJS) $(TARGET)

debug:
	@echo "$(INC_FLAGS)"
	@echo "$(SRCS)"
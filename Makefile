CC      = gcc
CFLAGS  = -Wall -Wextra -g
OBJS    = cvm.o lexer_cvm.o interp.o
TARGET  = cvm

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@

%.o: %.c hcvm.h
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET) $(ARGS)

o_clean:
	rm -f $(OBJS)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all run o_clean clean
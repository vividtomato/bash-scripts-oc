CC = gcc
CFLAGS = -Wall -Wextra -I. -g
LDLIBS = -llttng-ust -ldl
TARGETS = pipe-example fifo-example

all: $(TARGETS)

pipe-example: pipe-example.c fd-tracing.h
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

fifo-example: fifo-example.c fd-tracing.h
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

clean:
	rm -f $(TARGETS) /tmp/my_fifo

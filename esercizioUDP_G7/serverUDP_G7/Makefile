PROGRAMMA = server
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic

ifeq ($(OS),Windows_NT)
CC = gcc
PROGRAMMA = server.exe
LDLIBS += -lws2_32
PULISCI = cmd /C del /Q
else
PULISCI = $(RM)
endif

.PHONY: all clean
all: $(PROGRAMMA)

$(PROGRAMMA): server.c udp.c udp.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) server.c udp.c -o $@ $(LDLIBS)

clean:
	$(PULISCI) $(PROGRAMMA)

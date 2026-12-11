PROGRAMMA = client
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic

ifeq ($(OS),Windows_NT)
CC = gcc
PROGRAMMA = client.exe
LDLIBS += -lws2_32
PULISCI = cmd /C del /Q
else
PULISCI = $(RM)
endif

.PHONY: all clean
all: $(PROGRAMMA)

$(PROGRAMMA): client.c udp.c udp.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) client.c udp.c -o $@ $(LDLIBS)

clean:
	$(PULISCI) $(PROGRAMMA)

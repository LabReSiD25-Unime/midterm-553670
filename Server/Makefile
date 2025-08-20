CC = gcc
CFLAGS = -g -Wall
TARGET = server_finale
OBJS = server.o separa_stringa.o lista_concatenata.o comandi.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $<

check:
	@echo "\n=== Simboli main.o ==="
	nm main.o

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean check

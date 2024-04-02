TARGET = lab3a
CC = gcc

all: build strHandler.o menu.o table.o main
	$(CC) -o $(TARGET) build/*.o

build:
	mkdir build

strHandler.o:
	$(CC) -o build/strHandler.o -c strHandler/strHandler.c

menu.o:
	$(CC) -o build/menu.o -c controllers/menu.c

table.o:
	$(CC) -o build/table.o -c table/table.c

main:
	$(CC) -o build/main.o -c main.c

clean:
	rm -rf build $(TARGET)

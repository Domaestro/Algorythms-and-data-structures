TARGET = lab3b
CC = gcc

all: build strHandler.o controllers.o hashTable.o main
	$(CC) -o $(TARGET) build/*.o

build:
	mkdir build

strHandler.o:
	$(CC) -o build/strHandler.o -c strHandler/strHandler.c

controllers.o:
	$(CC) -o build/menu.o -c controllers/controllers.c

hashTable.o:
	$(CC) -o build/hashTable.o -c hashTable/hashTable.c

main:
	$(CC) -o build/main.o -c main.c

clean:
	rm -rf build $(TARGET)

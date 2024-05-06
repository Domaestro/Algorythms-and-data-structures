TARGET = lab4a
CC = gcc

all: build controllers.o tree.o main
	$(CC) -o $(TARGET) build/*.o -lreadline

build:
	mkdir build

controllers.o:
	$(CC) -o build/menu.o -c controllers/controllers.c

tree.o:
	$(CC) -o build/treeTable.o -c tree/tree.c

main:
	$(CC) -o build/main.o -c main.c
	
timing: 
	$(CC) -o timing timing.c tree/tree.c -lreadline
	
clean:
	rm -rf build $(TARGET)

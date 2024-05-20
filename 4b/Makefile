TARGET = lab4b
CC = gcc

all: build controllers.o rbTree.o main
	$(CC) -o $(TARGET) build/*.o -lreadline

build:
	mkdir build

controllers.o:
	$(CC) -o build/menu.o -c controllers/controllers.c

rbTree.o:
	$(CC) -o build/rbTree.o -c RBTree/rbTree.c

main:
	$(CC) -o build/main.o -c main.c
	

timing: 
	$(CC) -o timing timing.c RBTree/rbTree.c -lreadline
	
clean:
	rm -rf build $(TARGET)

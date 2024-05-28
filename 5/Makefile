TARGET = lab5
CC = gcc

all: build controllers.o graph.o main
	$(CC) -o $(TARGET) build/*.o -lreadline

build:
	mkdir build

controllers.o:
	$(CC) -o build/menu.o -c controllers/controllers.c

graph.o:
	$(CC) -o build/graph.o -c graph/graph.c

main:
	$(CC) -o build/main.o -c main.c
	
clean:
	rm -rf build $(TARGET)

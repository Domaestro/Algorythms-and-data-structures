TARGET = Lab2ab
CC = gcc

Vector : main.o stringHandler.o vectorStack.o
	$(CC) main.o stringHandler.o vectorStack.o -o $(TARGET)

List : main.o stringHandler.o listStack.o
	$(CC) main.o stringHandler.o listStack.o -o $(TARGET)

VectorDynamic :
	$(CC) -c -fPIC main.c -o main.o
	$(CC) -c -fPIC stringHandler.c -o stringHandler.o
	$(CC) -c -fPIC vectorStack.c -o vectorStack.o -DVECTORCONFIG
	$(CC) -shared main.o stringHandler.o vectorStack.o -o $(TARGET)
	

ListDynamic :
	$(CC) -c -fPIC main.c -o main.o
	$(CC) -c -fPIC stringHandler.c -o stringHandler.o
	$(CC) -c -fPIC listStack.c -o listStack.o -DVECTORCONFIG
	$(CC) -shared main.o stringHandler.o listStack.o -o $(TARGET)
	
	
main.o : main.c
	$(CC) -c main.c -o main.o	
	
stringHandler.o : stringHandler.c
	$(CC) -c stringHandler.c -o stringHandler.o

vectorStack.o : vectorStack.c
	$(CC) -c vectorStack.c -o vectorStack.o -DVECTORCONFIG

listStack.o : listStack.c
	$(CC) -c listStack.c -o listStack.o -DLISTCONFIG

clean :
	rm $(TARGET) *.o

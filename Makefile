CC = g++
CFLAGS = -std=c++11 -Wall

all: checkpack testPoint testShape

checkpack: checkpack.o Domain.o Point.o Shape.o
	$(CC) $(CFLAGS) -o checkpack checkpack.o Domain.o Point.o Shape.o

testPoint: testPoint.o Point.o
	$(CC) $(CFLAGS) -o testPoint testPoint.o Point.o

testShape: testShape.o Point.o Shape.o
	$(CC) $(CFLAGS) -o testShape testShape.o Point.o Shape.o

checkpack.o: checkpack.cpp Domain.h
	$(CC) $(CFLAGS) -c checkpack.cpp

Domain.o: Domain.cpp Domain.h Shape.h
	$(CC) $(CFLAGS) -c Domain.cpp

Point.o: Point.cpp Point.h
	$(CC) $(CFLAGS) -c Point.cpp

Shape.o: Shape.cpp Shape.h Point.h
	$(CC) $(CFLAGS) -c Shape.cpp

testPoint.o: testPoint.cpp Point.h
	$(CC) $(CFLAGS) -c testPoint.cpp

testShape.o: testShape.cpp Shape.h Point.h
	$(CC) $(CFLAGS) -c testShape.cpp

clean:
	rm -rf *.o checkpack testPoint testShape

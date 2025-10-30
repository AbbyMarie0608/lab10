CC = g++
CFLAGS = -Wall

TARGETS = lab10

all: $(TARGETS)

lab10: lab10.o
	$(CC) $(CFLAGS) lab10.o -c lab10

run: lab10
	./lab10

clean:
	rm -f *.o $(TARGETS)
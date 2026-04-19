CC = clang
CFLAGS = -std=c99 -Wall -pedantic -fPIC -I./src

all: bin/a0

obj/util.o: src/util.c src/util.h
	mkdir -p obj
	$(CC) $(CFLAGS) -c src/util.c -o obj/util.o

lib/libutil.so: obj/util.o
	mkdir -p lib
	$(CC) -shared -fPIC obj/util.o -o lib/libutil.so

obj/main.o: src/main.c src/util.h
	mkdir -p obj
	$(CC) $(CFLAGS) -c src/main.c -o obj/main.o

bin/a0: obj/main.o lib/libutil.so
	mkdir -p bin
	$(CC) obj/main.o -L./lib -lutil -o bin/a0

clean:
	rm -f obj/*.o

cleaner: clean
	rm -f lib/*.so bin/a0

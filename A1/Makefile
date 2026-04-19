CC = clang
CFLAGS = -std=c99 -Wall -pedantic -fPIC -I./src

all: lib/libarray.so lib/liblist.so lib/libmem.so bin/test0

obj/array.o: src/array.c src/array.h
	mkdir -p obj
	$(CC) $(CFLAGS) -c src/array.c -o obj/array.o

lib/libarray.so: obj/array.o
	mkdir -p lib
	$(CC) -shared -fPIC obj/array.o -o lib/libarray.so

obj/list.o: src/list.c src/list.h
	mkdir -p obj
	$(CC) $(CFLAGS) -c src/list.c -o obj/list.o

lib/liblist.so: obj/list.o
	mkdir -p lib
	$(CC) -shared -fPIC obj/list.o -o lib/liblist.so

obj/mem.o: src/mem.c src/mem.h
	mkdir -p obj
	$(CC) $(CFLAGS) -c src/mem.c -o obj/mem.o

lib/libmem.so: obj/mem.o
	mkdir -p lib
	$(CC) -shared -fPIC obj/mem.o -o lib/libmem.so

obj/test0.o: src/test0.c src/array.h src/list.h src/mem.h
	mkdir -p obj
	$(CC) $(CFLAGS) -c src/test0.c -o obj/test0.o

bin/test0: obj/test0.o lib/libarray.so lib/liblist.so lib/libmem.so
	mkdir -p bin
	$(CC) obj/test0.o -L./lib -larray -llist -lmem -o bin/test0

clean:
	rm -f obj/*.o

cleaner: clean
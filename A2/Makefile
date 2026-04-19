CC = clang
CFLAGS = -std=c99 -Wall -pedantic -fPIC -I./src

all: bin/preorder bin/inorder bin/postorder bin/calculate bin/heap

obj/preorder.o: src/preorder.c
	mkdir -p obj
	$(CC) $(CFLAGS) -c src/preorder.c -o obj/preorder.o

bin/preorder: obj/preorder.o
	mkdir -p bin
	$(CC) obj/preorder.o -o bin/preorder

obj/inorder.o: src/inorder.c
	mkdir -p obj
	$(CC) $(CFLAGS) -c src/inorder.c -o obj/inorder.o

bin/inorder: obj/inorder.o
	mkdir -p bin
	$(CC) obj/inorder.o -o bin/inorder

obj/postorder.o: src/postorder.c
	mkdir -p obj
	$(CC) $(CFLAGS) -c src/postorder.c -o obj/postorder.o

bin/postorder: obj/postorder.o
	mkdir -p bin
	$(CC) obj/postorder.o -o bin/postorder

obj/calculate.o: src/calculate.c
	mkdir -p obj
	$(CC) $(CFLAGS) -c src/calculate.c -o obj/calculate.o

bin/calculate: obj/calculate.o
	mkdir -p bin
	$(CC) obj/calculate.o -o bin/calculate

obj/heap.o: src/heap.c
	mkdir -p obj
	$(CC) $(CFLAGS) -c src/heap.c -o obj/heap.o

bin/heap: obj/heap.o
	mkdir -p bin
	$(CC) obj/heap.o -o bin/heap

clean:
	rm -f obj/*.o

cleaner: clean
	rm -f bin/*

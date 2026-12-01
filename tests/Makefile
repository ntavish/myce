LIB_SRC=$(wildcard ../lib/*.c)
LIB_INC=../lib/

all: run

build:
	mkdir -p build

alloc_test: build
	$(CC) $(CFLAGS) -I$(LIB_INC) -o build/$@ $(LIB_SRC) alloc_test.c

run: alloc_test
	./build/alloc_test

.PHONY: build clean

clean:
	rm -rf build/

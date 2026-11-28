LIB_SRC=$(wildcard ../lib/*.c)
LIB_INC=../lib/

all: ccr

build:
	mkdir -p build

ccr: build
	$(CC) $(CFLAGS) -I$(LIB_INC) -o build/$@ $(LIB_SRC) ccr.c

.PHONY: build clean

clean:
	rm -rf build/

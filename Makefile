# Project requires C11

export CFLAGS := -ggdb -Wall -Wextra -std=c11 -Wno-unused-parameter -Wno-unused-value -fsanitize=address,undefined

all: tools run_tests

tools:
	$(MAKE) -C tools

run_tests:
	$(MAKE) -C tests run

gen_compile_commands_json:
	# this is https://github.com/rizsotto/Bear (on ubuntu, packaged as bear)
	bear -- $(MAKE)

clean:
	$(MAKE) -C tools clean
	$(MAKE) -C tests clean

.PHONY: tools tests gen_compile_commands_json clean

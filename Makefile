# Project requires C11

export CFLAGS := -ggdb -Wall -Wextra -std=c11 -Wno-unused-parameter -Wno-unused-value

all: tools

tools:
	$(MAKE) -C tools

gen_compile_commands_json:
	# this is https://github.com/rizsotto/Bear (on ubuntu, packaged as bear)
	bear -- $(MAKE)

.PHONY: tools gen_compile_commands_json

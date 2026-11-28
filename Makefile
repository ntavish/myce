export CFLAGS := -ggdb -Wall -Wextra -std=c11 -Wno-unused-parameter -Wno-unused-value

tools:
	$(MAKE) -C tools

.PHONY: tools

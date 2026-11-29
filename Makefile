export CFLAGS := -ggdb -Wall -Wextra -std=c99 -Wno-unused-parameter -Wno-unused-value

tools:
	$(MAKE) -C tools

.PHONY: tools

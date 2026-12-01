#include "myce_alloc.h"

int main()
{
	struct myce_arena *arena = arena_init(1);

	for (int i = 0; i < 10000; i++) {
		(void) arena_alloc(arena, 10000, 0);
	}

	arena_destroy(arena);
	
	return 0;
}

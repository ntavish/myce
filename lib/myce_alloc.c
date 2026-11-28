#include <stddef.h>
#include <stdlib.h>
#include "alloc.h"

void *arena_alloc(arena_t *arena, size_t size)
{
	sizeof(max_align_t);
	return malloc(size);
}

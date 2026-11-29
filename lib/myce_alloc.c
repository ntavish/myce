#include <stddef.h>
#include <stdlib.h>
#include "myce_alloc.h"

/* this lives at the beginning of each region, its own address is same as the region address */
struct myce_arena_block {
	size_t total_size; /* region_size + header size + padding */
	size_t used;
	struct myce_arena_block *next;
};

/*
 * this should be in the caller stack, so need to move this to public header while keeping things opaque somehow..
 */
struct myce_rewind_marker {
	struct myce_arena_block *mark_region;
	size_t mark_capacity;
};

/* To keep things simple, this get's its own `malloc` */
struct myce_arena {
	size_t block_size;
	struct myce_arena_block *first;
	struct myce_arena_block *current;
};

/**
 * NOTE:
 * - oversized allocation will live behind the current block to avoid wasting space, but are freed on arena_reset.
 */

void *arena_alloc(struct myce_arena *arena, size_t size, size_t alignment)
{
	return malloc(size);
}

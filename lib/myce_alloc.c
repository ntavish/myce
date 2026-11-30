#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "myce_alloc.h"

/* Each arena instantiates this. For simplicity, this gets its own `malloc` and doesn't live in an arena region */
struct myce_arena {
	size_t block_size;
	struct myce_arena_block *first;
	struct myce_arena_block *current;
};

/* this lives at the beginning of each region, its own address is same as the region address */
struct myce_arena_block {
	size_t total_size; /* this is the total allocation size, i.e. it includes header/padding */
	uintptr_t alloc_head;
	struct myce_arena_block *next;
};

/*
	TODO: rewind is something for later
	this should be in the caller stack, so need to move this to public header while keeping things opaque somehow..

	struct myce_rewind_marker {
		struct myce_arena_block *mark_region;
		size_t mark_capacity;
	};
*/

/* NOTE: _Alignof() is guaranteed to be power of 2, so use with _Alignof(max_align_t) */
#define ROUND_UP_ALIGN_POW2(val, alignment)		(((val) + (alignment) - 1) & ~((alignment) - 1)) 
#define ROUND_UP_ALIGN(val, alignment)			((((val) + (alignment) - 1) / (alignment)) * (alignment))

/* myce_arena_block plus any padding lives at start of the region */
static inline struct myce_arena_block *allocate_region(size_t capacity)
{
	/* allocate capacity + header + any padding */
	size_t header_rounded = ROUND_UP_ALIGN_POW2(sizeof(struct myce_arena_block), _Alignof(max_align_t));
	size_t total = capacity + header_rounded;
	if (total < capacity) {
		/* somehow, overflow, bug in caller probably */
		abort();
	}
	struct myce_arena_block *header = malloc(total);
	if (header == NULL) {
		abort();
	}
	header->alloc_head = (uintptr_t)header + header_rounded;
	header->total_size = total;
	header->next = NULL;

	return header;
}

struct myce_arena *arena_init(size_t min_block_size)
{
	/* arena instance is allocated in its own memory so that each region's allocation looks the same */
	struct myce_arena *new_arena = malloc(sizeof(struct myce_arena));

	if (new_arena == NULL) {
		abort();
	}

	new_arena->block_size = min_block_size;
	new_arena->first = allocate_region(new_arena->block_size);
	new_arena->current = new_arena->first;

	return new_arena;
}

/**
 * NOTE:
 * Optimizations:
 * 	 - oversized allocation can live behind the current block to avoid wasting space,
 *     and are freed on arena_reset because the size was custom for the allocation
 */
void *arena_alloc(struct myce_arena *arena, size_t size, size_t alignment)
{
	assert(arena != NULL);
	uintptr_t adjusted_head = ROUND_UP_ALIGN(arena->current->alloc_head,
	                                         (alignment == 0) ? _Alignof(max_align_t) : alignment);
	uintptr_t block_end = ((uintptr_t)arena->current + arena->current->total_size);
	/* NOTE: careful about uintptr_t subtraction, wrap around to very large number */
	if (adjusted_head > block_end) {
		/* not enough space in current block */
		goto handle_no_spc;
	}
	if ((block_end - adjusted_head) < size ) {
		/* either block is full, or `size` is greater than `block_size` */
		goto handle_no_spc;
	} else {
		/* we have space in current block */
		arena->current->alloc_head = adjusted_head + size;
		return (void *)adjusted_head;
	}
handle_no_spc:
	/* TODO: for now behave like a fixed size allocator */
	abort();
}

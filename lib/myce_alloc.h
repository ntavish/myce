/**
 * @file alloc.h
 * @brief a general purpose arena allocator
 * @date Monday 30 November 2026 01:29:54 AM JST
 */

#ifndef MYCE_ALLOC_H
#define MYCE_ALLOC_H

#include <stddef.h>

/**
 * Arena allocator data. Caller must at least initialize to zero on first call.
 */
typedef struct {
	size_t block_size; /* If not 0: will be rounded up to closest power of two */
	size_t align;      /* if 0, will be max_align_t for all allocations */

	/* internal */
	/* TBU */
} arena_t;

/**
 * @brief Allocate memory
 *
 * @param[in/out] arena Pointer to a valid `arena_t`. See definition for usage.
 * @param[in] size Requested size
 * @retval Pointer to allocated memory, or NULL when it could not be allocated.
 */
void *arena_malloc(arena_t *arena, size_t size);

/**
 * @brief Destroy arena
 */
void arena_destroy(arena_t *arena);

#endif /* MYCE_ALLOC_H */

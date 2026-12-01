/**
 * @file myce_alloc.h
 * @brief a general purpose arena allocator mainly for using in this project.
 * @date Monday 30 November 2026
 */

#ifndef MYCE_ALLOC_H
#define MYCE_ALLOC_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Arena allocator data.
 */
struct myce_arena;

/**
 * @brief Initialize an arena for use.
 * @param[in] min_block_size Size of the initial region and subsequent regions.
 * Note that oversized allocations will use requested size. A single `min_block_size` allocation
 * is guaranteed to fit inside one region. (with default alignment, `max_align_t`).
 * @return Initialized arena.
 */
struct myce_arena *arena_init(size_t min_block_size);

/**
 * @brief Allocate memory
 *
 * @param[in,out] arena Pointer returned via `arena_init()`
 * @param[in] size Requested size
 * @param[in] alignment Alignment of allocated memory. Clamped to alignment of `max_align_t`,
 * and 0 gives the same (default).
 *
 * @return Pointer to allocated memory. If size is 0, a unique pointer is returned.
 * If memory could not be allocated, `abort()`.
 */
void *arena_alloc(struct myce_arena *arena, size_t size, size_t alignment);

/**
 * @brief Destroy arena
 *
 * @param[in,out] arena Pointer to a valid and initialized arena.
 */
void arena_destroy(struct myce_arena *arena);

/**
 * @brief Reset arena without freeing regions (except oversized allocations). All previous allocations are invalid.
 *
 * @param[in,out] arena Pointer to a valid and initialized arena.
 */
void arena_reset(struct myce_arena *arena);

#ifdef __cplusplus
}
#endif

#endif /* MYCE_ALLOC_H */

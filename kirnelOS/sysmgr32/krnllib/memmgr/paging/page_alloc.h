#pragma once

#include <stdint.h>

#define PAGE_SIZE_EXP (12UL)             // The exponent of the size of a page in bytes in memory.
#define PAGE_SIZE (1UL << PAGE_SIZE_EXP) // The number of bytes in a page in memory.

/// @brief An allocation node. The position of the allocation node and in its order determines the size of the starting page it's pointing to.
typedef struct __attribute__((packed))
{
    /// @brief The previous allocation node in its order list. Note that it is relative to the starting node of its order and one-indexed.
    uint32_t Previous;

    /// @brief The next allocation node in its order list. Note that it is relative to the starting node of its order and one-indexed.
    uint32_t Next;
} AllocationNode;

/// @brief The number of bytes of the allocation tree.
extern uint32_t allocationTreeLength;

/// @brief The address of the allocation tree.
extern const char *treeLocation;

/// @brief Allocates and returns the starting physical address to a free zeroed-out memory chunk of the given number of pages.
/// @param numPages The number of pages to allocate.
/// @param remainder The location of where to return the extra pages onto.
/// @return The starting physical memory address of the free pages.
void *allocate_strict(uint32_t numPages, uint32_t *remainder);

/// @brief Tries to allocate a given number of pages exactly, returns the first chunk, and yields the remainder. This function should repeatedly be called with the remainder as the new number of pages.
/// @param numPages The number of pages to allocate.
/// @param remainder The location of where to return the remainder onto.
/// @return The starting physical memory address of the free pages.
void *try_allocate(uint32_t numPages, uint32_t *remainder);

/// @brief Frees the given physical address with the given order.
/// @param order The order of the address.
/// @param address The starting address. Must be physical.
void deallocate(uint32_t order, void *address);

/// @brief Initialises the memory allocation table.
void init_allocator();

/// @brief Locates the memory allocation table.
void locate_allocator();

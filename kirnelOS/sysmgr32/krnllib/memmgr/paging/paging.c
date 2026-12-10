#include "paging.h"
#include "memmgr/kernel_virtual_layout.h"
#include "memory/memcopy.h"
#include "page_alloc.h"
#include "utils/bitfield.h"
#include <stdbool.h>
#include <stdint.h>

BITFIELD(ptePresent, 0, 1);
BITFIELD(pteReadOrWrite, 1, 1);
BITFIELD(pteUserOrSuper, 2, 1);
BITFIELD(ptePageWriteThrough, 3, 1);
BITFIELD(ptePageCacheDisable, 4, 1);
BITFIELD(pteAccessed, 5, 1);
BITFIELD(pteDirty, 6, 1);
BITFIELD(ptePageAttributeTableSupported, 7, 1);
BITFIELD(pteGlobal, 8, 1);
BITFIELD(pteAvailable, 9, 3);
BITFIELD(ptePage, 12, 20);

BITFIELD(pdePresent, 0, 1);
BITFIELD(pdeReadOrWrite, 1, 1);
BITFIELD(pdeUserOrSuper, 2, 1);
BITFIELD(pdePageWriteThrough, 3, 1);
BITFIELD(pdePageCacheDisable, 4, 1);
BITFIELD(pdeAccessed, 5, 1);
BITFIELD(pdeDirty, 6, 1);
BITFIELD(pdePageSize, 7, 1);
BITFIELD(pdeAvailable, 8, 4);
BITFIELD(pdePage, 12, 20);

BITFIELD(addressOffset, 0, 12);
BITFIELD(addressPage, 12, 10);
BITFIELD(addressDirectory, 22, 10);

/// @brief The structure of the virtual memory operations buffer page table.
typedef struct
{
    /// @brief The buffer that points to its own page directory.
    PageDirectory selfDirectory;

    /// @brief The buffer that points to its own page table.
    PageTable selfTable;

    /// @brief All the usable buffers, extensible for more than one logical CPU processor.
    Page buffers[1022];
} VirtualMemoryOperations;

#define VIRT_MEMOP_BUFFER ((VirtualMemoryOperations *)(0xFFC00000)) // The starting pointer of the virtual memory operations buffer.

/// @brief The behavior for when traversing through a page directory.
typedef enum
{
    /// @brief Gets the page table.
    ForPageTable,

    /// @brief Gets the page.
    ForPage
} TraversalType;

bool pagingEnabled = false;
PageDirectory *selfMemorySpace = (PageDirectory *)KERNEL_NULL_PTR;

// TODO: Change this if we are using more than one CPU processor.
uint16_t cpuBufferIndex;
Page *cpuBuffer;

void configure_mem_buffer(uint16_t bufferIndex)
{
    cpuBufferIndex = bufferIndex;
    cpuBuffer = &(VIRT_MEMOP_BUFFER->buffers[bufferIndex]);
}

/// @brief Loads the given physicalPage onto the assigned virtual memory operations buffer for this CPU. Paging must be enabled.
/// @param physicalPage The physical page to load.
void load(void *physicalPage)
{
    if (!pagingEnabled)
    {
        // Paging is not enabled; simply set the buffer to the location.
        cpuBuffer = physicalPage;
        return;
    }

    PageTable *dir = &VIRT_MEMOP_BUFFER->selfTable;

    // Set the entry.
    PageTableEntry *ptEntry = &(*dir)[cpuBufferIndex + 2];
    *ptEntry = 0;
    bit_set(ptEntry, (uint32_t)physicalPage >> PAGE_SIZE_EXP, ptePageBitmask);
    bit_set(ptEntry, 1, ptePresentBitmask);
    bit_set(ptEntry, 1, pteReadOrWriteBitmask);
    bit_set(ptEntry, 0, pteUserOrSuperBitmask);

    invalidate_page((void *)cpuBuffer);
}

/// @brief Sets up the given page directory to be able to perform virtual memory operations on itself.
/// @param directory The physical address of the page directory to bootstrap.
void bootstrap(PageDirectory *directory)
{
    // Bootstrap the page table into the directory.
    load(directory);
    PageDirectory *dirLocation = (PageDirectory *)cpuBuffer;

    uint32_t _;
    PageTable *virtMemOpTable = allocate_strict(1, &_);

    // Set the entry.
    PageDirectoryEntry *pdEntry = &(*dirLocation)[1023];
    *pdEntry = 0;
    bit_set(pdEntry, (uint32_t)virtMemOpTable >> PAGE_SIZE_EXP, pdePageBitmask);
    bit_set(pdEntry, 1, pdePresentBitmask);
    bit_set(pdEntry, 1, pdeReadOrWriteBitmask);
    bit_set(pdEntry, 0, pdeUserOrSuperBitmask);

    // Bootstrap the page directory and page table into itself.
    load(virtMemOpTable);
    PageTable *memOpLocation = (PageTable *)cpuBuffer;
    PageTableEntry *ptEntry;

    // Page directory.
    ptEntry = &(*memOpLocation)[0];
    *ptEntry = 0;
    bit_set(ptEntry, (uint32_t)directory >> PAGE_SIZE_EXP, ptePageBitmask);
    bit_set(ptEntry, 1, ptePresentBitmask);
    bit_set(ptEntry, 1, pteReadOrWriteBitmask);
    bit_set(ptEntry, 0, pteUserOrSuperBitmask);

    // Page table of index 1023.
    ptEntry = &(*memOpLocation)[1];
    *ptEntry = 0;
    bit_set(ptEntry, (uint32_t)virtMemOpTable >> PAGE_SIZE_EXP, ptePageBitmask);
    bit_set(ptEntry, 1, ptePresentBitmask);
    bit_set(ptEntry, 1, pteReadOrWriteBitmask);
    bit_set(ptEntry, 0, pteUserOrSuperBitmask);
}

/// @brief Gets the physical page-aligned address of the given page from the loaded page table.
/// @param index The index from the page table to find.
/// @return The physical page-aligned address. If it doesn't exist, it is a null pointer.
void *get_page(uint32_t index)
{
    // Note: this assumes that the necessary page table is loaded into the correct CPU buffer; otherwise it is undefined behavior.
    PageTableEntry entry = (*(PageTable *)cpuBuffer)[index];
    if (!bit_get(entry, ptePresentBitmask))
    {
        return (void *)KERNEL_NULL_PTR;
    }

    return (void *)(bit_get(entry, ptePageBitmask) << PAGE_SIZE_EXP);
}

/// @brief Gets the physical page-aligned address of the given page table from the loaded page directory.
/// @param index The index from the page directory to find.
/// @return The physical page-aligned address. If it doesn't exist, it is a null pointer.
void *get_page_table(uint32_t index)
{
    // Note: this assumes that the necessary page directory is loaded into the correct CPU buffer; otherwise it is undefined behavior.
    PageDirectoryEntry ptEntry = (*(PageDirectory *)cpuBuffer)[index];
    if (!bit_get(ptEntry, pdePresentBitmask))
    {
        return (void *)KERNEL_NULL_PTR;
    }

    return (void *)(bit_get(ptEntry, pdePageBitmask) << PAGE_SIZE_EXP);
}

/// @brief Maps a page by the index to a physicalPage.
/// @param index The index in the loaded page table to map.
/// @param physicalPage The physical page-aligned address to map to.
/// @param canWrite The page can be written to; otherwise it is read-only.
/// @param userAccessible The page can be accessible by the user; otherwise it is only accessible by the supervisor.
/// @param global The page is global regardless of page directory changes.
/// @return The physical page that was mapped to.
Page *map_page(uint32_t index, void *physicalPage, bool canWrite, bool userAccessible, bool global)
{
    // Note: this assumes that the necessary page table is loaded into the correct CPU buffer; otherwise it is undefined behavior.
    PageTable *table = (PageTable *)cpuBuffer;

    // Set entry.
    PageTableEntry *ptEntry = &(*table)[index];
    *ptEntry = 0;
    bit_set(ptEntry, (uint32_t)physicalPage >> PAGE_SIZE_EXP, ptePageBitmask);
    bit_set(ptEntry, 1, ptePresentBitmask);
    bit_set(ptEntry, canWrite, pteReadOrWriteBitmask);
    bit_set(ptEntry, userAccessible, pteUserOrSuperBitmask);
    bit_set(ptEntry, global, pteGlobalBitmask);

    return (Page *)physicalPage;
}

/// @brief Maps a page table by the index to a physicalPage.
/// @param index The index in the loaded page directory to map.
/// @param physicalPage The physical page-aligned address to map to. Null pointer to allocate a new page.
/// @param canWrite The page can be written to; otherwise it is read-only.
/// @param userAccessible The page can be accessible by the user; otherwise it is only accessible by the supervisor.
/// @return The physical page that was mapped to.
PageTable *map_page_table(uint32_t index, void *physicalPage, bool canWrite, bool userAccessible)
{
    if (physicalPage == (void *)KERNEL_NULL_PTR)
    {
        uint32_t _;
        physicalPage = allocate_strict(1, &_);
    }

    // Note: this assumes that the necessary page directory is loaded into the correct CPU buffer; otherwise it is undefined behavior.
    PageDirectory *directory = (PageDirectory *)cpuBuffer;

    // Set the entry.
    PageDirectoryEntry *pdEntry = &(*directory)[index];
    *pdEntry = 0;
    bit_set(pdEntry, (uint32_t)physicalPage >> PAGE_SIZE_EXP, pdePageBitmask);
    bit_set(pdEntry, 1, pdePresentBitmask);
    bit_set(pdEntry, canWrite, pdeReadOrWriteBitmask);
    bit_set(pdEntry, userAccessible, pdeUserOrSuperBitmask);

    return (PageTable *)physicalPage;
}

/// @brief Unmaps a page from a given index.
/// @param index The index in the loaded page table to unmap.
/// @param type Additional instructions for unmapping pages.
void unmap_page(uint32_t index, PageFreeType type)
{
    // Note: this assumes that the necessary page table is loaded into the correct CPU buffer; otherwise it is undefined behavior.
    PageTable *table = (PageTable *)cpuBuffer;
    PageTableEntry *ptEntry = &(*table)[index];

    if (type & FreePages && bit_get(*ptEntry, ptePresentBitmask))
    {
        deallocate(1, (void *)(bit_get(*ptEntry, ptePageBitmask) << PAGE_SIZE_EXP));
    }

    bit_clear(ptEntry, ptePresentBitmask);
}

/// @brief Unmaps a page table from a given index.
/// @param index The index in the loaded page directory to unmap.
/// @param type Additional instructions for unmapping page tables.
void unmap_page_table(uint32_t index, PageFreeType type)
{
    // Note: this assumes that the necessary page directory is loaded into the correct CPU buffer; otherwise it is undefined behavior.
    PageDirectory *table = (PageDirectory *)cpuBuffer;
    PageDirectoryEntry *entry = &(*table)[index];

    if (type & FreePageTables && bit_get(*entry, pdePresentBitmask))
    {
        deallocate(1, (void *)(bit_get(*entry, pdePageBitmask) << PAGE_SIZE_EXP));
    }

    bit_clear(entry, pdePresentBitmask);
}

void *virt_to_phys(PageDirectory *directory, Address virtualAddress)
{
    load(directory);

    // Get the address of the page table.
    PageTable *table = (PageTable *)get_page_table(bit_get(virtualAddress.Raw, addressDirectoryBitmask));
    load(table);

    // Get the address of the page.
    Page *page = (Page *)get_page(bit_get(virtualAddress.Raw, addressPageBitmask));
    return (void *)((char *)page + bit_get(virtualAddress.Raw, addressOffsetBitmask));
}

void map(PageDirectory *directory, Address virtualPageStart, void *physicalPageStart, uint32_t numPages, bool canWrite, bool userAccessible, bool global)
{
    Address physical = {.Address = physicalPageStart};
    bit_clear(&physical.Raw, addressOffsetBitmask);
    bit_clear(&virtualPageStart.Raw, addressOffsetBitmask);

    bool updatePageTable = true;
    while (numPages > 0)
    {
        if (updatePageTable)
        {
            uint32_t vpsDirectory = bit_get(virtualPageStart.Raw, addressDirectoryBitmask);

            // Go to the next page table.
            load(directory);
            PageTable *pageTable = get_page_table(vpsDirectory);

            if (pageTable == (PageTable *)KERNEL_NULL_PTR)
            {
                // Create a new page table.
                pageTable = map_page_table(vpsDirectory, (void *)KERNEL_NULL_PTR, canWrite, userAccessible);
                load(pageTable);
                zero_fill((void *)cpuBuffer, sizeof(PageTable));
            }
            else
            {
                load(pageTable);
            }

            updatePageTable = false;
        }

        // Map the page.
        map_page(bit_get(virtualPageStart.Raw, addressPageBitmask), physical.Address, canWrite, userAccessible, global);
        if (directory == selfMemorySpace)
        {
            invalidate_page(virtualPageStart.Address);
        }

        virtualPageStart.Raw += PAGE_SIZE;
        physical.Raw += PAGE_SIZE;
        numPages--;
        if (bit_get(virtualPageStart.Raw, addressPageBitmask) == 0)
        {
            updatePageTable = true;
        }
    }
}

void map_to_free(PageDirectory *directory, Address virtualPageStart, uint32_t numPages, bool canWrite, bool userAccessible, bool global)
{
    bit_clear(&virtualPageStart.Raw, addressOffsetBitmask);

    while (numPages > 0)
    {
        uint32_t remainder;
        void *physicalPage = try_allocate(numPages, &remainder);

        map(directory, virtualPageStart, physicalPage, numPages - remainder, canWrite, userAccessible, global);

        virtualPageStart.Raw += (numPages - remainder) << PAGE_SIZE_EXP;
        numPages = remainder;
    }
}

void unmap(PageDirectory *directory, Address virtualPageStart, uint32_t numPages, PageFreeType type)
{
    bit_clear(&virtualPageStart.Raw, addressOffsetBitmask);

    bool updatePageTable = true, canUnmapPageTable = bit_get(virtualPageStart.Raw, addressPageBitmask) == 0;
    while (numPages > 0)
    {
        if (updatePageTable)
        {
            uint32_t vpsDirectory = bit_get(virtualPageStart.Raw, addressDirectoryBitmask);

            // Go to the next page table.
            load(directory);

            PageTable *pageTable = get_page_table(vpsDirectory);
            if (pageTable == (PageTable *)KERNEL_NULL_PTR)
            {
                if (numPages > NUM_ENTRIES)
                {
                    numPages -= NUM_ENTRIES;
                    vpsDirectory++;
                    bit_set(&virtualPageStart.Raw, vpsDirectory, addressDirectoryBitmask);
                    continue;
                }
                return;
            }

            if (canUnmapPageTable)
            {
                // TODO: Invalidate all pages in the page table.
                // Unmap page table.
                unmap_page_table(vpsDirectory, type);
            }

            load(pageTable);
            updatePageTable = false;
        }

        // Unmap page.
        unmap_page(bit_get(virtualPageStart.Raw, addressPageBitmask), type);
        if (directory == selfMemorySpace)
        {
            invalidate_page(virtualPageStart.Address);
        }

        virtualPageStart.Raw += PAGE_SIZE;
        numPages--;
        if (bit_get(virtualPageStart.Raw, addressPageBitmask) == 0)
        {
            updatePageTable = true;
            canUnmapPageTable = true;
        }
    }
}

/// @brief Maps the kernel space, assuming paging is already enabled and the current page directory contains the kernel space.
/// @param directory The physical page directory to map the kernel space onto.
void map_kernel_space(PageDirectory *directory)
{
    load(directory);

    // TODO: Move these magic numbers into constexpr functions.
    // Essentially computes the starting pointers of page table index 768 in the directories (which is 0xC0000000).
    void *kernelSpaceSource = (void *)&(VIRT_MEMOP_BUFFER->selfDirectory[768]);
    void *kernelSpaceDestination = (void *)&((*(PageTable *)cpuBuffer)[768]);

    copy_to(kernelSpaceSource, kernelSpaceDestination, (1023 - 768) * sizeof(PageDirectoryEntry));
}

PageDirectory *create_directory()
{
    uint32_t _;
    PageDirectory *directory = allocate_strict(1, &_);

    bootstrap(directory);
    if (pagingEnabled)
    {
        map_kernel_space(directory);
    }

    return directory;
}

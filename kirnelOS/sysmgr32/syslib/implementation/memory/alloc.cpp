#include "memory/alloc.hpp"
#include "memory/memory.h"
#include "size.hpp"

void *operator new(KirnelOS::SizeType size)
{
    return allocate_bytes(size);
}

void *operator new[](KirnelOS::SizeType size)
{
    return allocate_bytes(size);
}

void operator delete(void *object) noexcept
{
    free_mem(object);
}

void operator delete[](void *object) noexcept
{
    free_mem(object);
}

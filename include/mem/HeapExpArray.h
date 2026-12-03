#ifndef MEM_HEAPEXPARRAY_H
#define MEM_HEAPEXPARRAY_H

#include "types.h"

namespace mem {

class IAllocator;

class HeapExpArray {
public:
    HeapExpArray(IAllocator& allocator, u32 heapSize, u32 heapCount, const char* name);
    ~HeapExpArray();

private:
    // TODO: the members (the blocks are a RuntimeFixedArray<Block>).
    u8 _0[0x38];
};

}  // namespace mem

#endif

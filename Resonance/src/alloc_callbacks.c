#include "resonance/alloc_callbacks.h"

RsResult rsCreateAllocationCallbacks(const RsMallocFun malloc, const RsReallocFun realloc, const RsFreeFun free, RsAllocationCallbacks* pAllocCallbacks)
{
    if (!pAllocCallbacks) return RS_INVALID_ARGS;
    if (!(malloc && realloc && free))
    {
        pAllocCallbacks->malloc = NULL;
        pAllocCallbacks->realloc = NULL;
        pAllocCallbacks->free = NULL;
        return RS_INVALID_ARGS;
    }

    pAllocCallbacks->malloc = malloc;
    pAllocCallbacks->realloc = realloc;
    pAllocCallbacks->free = free;
    return RS_SUCCESS;
}

RsResult rsCreateDefaultAllocationCallbacks(RsAllocationCallbacks* pAllocCallbacks)
{
    return rsCreateAllocationCallbacks(malloc, realloc, free, pAllocCallbacks);
}

#ifndef RESONANCE_ALLOC_CALLBACKS_H
#define RESONANCE_ALLOC_CALLBACKS_H
#include "result.h"
#include <stdlib.h>

#define RESONANCE_GET_MALLOC(pAlloc) (pAlloc ? pAlloc->malloc : malloc)
#define RESONANCE_GET_REALLOC(pAlloc) (pAlloc ? pAlloc->realloc : realloc)
#define RESONANCE_GET_FREE(pAlloc) (pAlloc ? pAlloc->free : free)

typedef void* (*RsMallocFun)(size_t size);
typedef void* (*RsCallocFun)(size_t count, size_t size);
typedef void* (*RsReallocFun)(void* ptr, size_t size);
typedef void (*RsFreeFun)(void* ptr);

typedef struct RsAllocationCallbacks
{
    RsMallocFun malloc;
    RsReallocFun realloc;
    RsFreeFun free;
} RsAllocationCallbacks;

RsResult rsCreateAllocationCallbacks(RsMallocFun malloc, RsReallocFun realloc, RsFreeFun free, RsAllocationCallbacks* pAllocCallbacks);
RsResult rsCreateDefaultAllocationCallbacks(RsAllocationCallbacks* pAllocCallbacks);
#endif

#include "resonance/instance.h"
#include "resonance/alloc_callbacks.h"
#include <stdlib.h>
#include <string.h>

RsResult rsCreateInstance(const RsInstanceCreateInfo* pCreateInfo, const RsAllocationCallbacks* pAllocCallbacks, RsInstance* pInstance)
{
    if (!pCreateInfo || !pInstance) return RS_INVALID_ARGS;

    const RsMallocFun pMalloc = (pAllocCallbacks && pAllocCallbacks->malloc) ? pAllocCallbacks->malloc : malloc;
    *pInstance = (RsInstance)pMalloc(sizeof(RsInstance_T));

    const size_t len = strlen(pCreateInfo->applicationName);
    (*pInstance)->applicationName = (char*)malloc(len + 1);
    strncpy((*pInstance)->applicationName, pCreateInfo->applicationName, len);
    (*pInstance)->applicationName[len] = 0;


    return RS_SUCCESS;
}

void rsDestroyInstance(const RsAllocationCallbacks* pAllocCallbacks, RsInstance instance)
{
    if (!instance) return;
    const RsFreeFun pFree = (pAllocCallbacks && pAllocCallbacks->free) ? pAllocCallbacks->free : free;
    pFree(instance->applicationName);
    pFree(instance);
}

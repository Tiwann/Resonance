#include "resonance/command_allocator.h"
#include "resonance/command_buffer.h"

RsResult rsCreateCommandAllocator(RsDevice device, const RsCommandAllocatorCreateInfo* pCreateInfo, const RsAllocationCallbacks* pAllocCallbacks, RsCommandAllocator* pCmddAllocator)
{
    if (!device) return RS_INVALID_ARGS;
    if (!pCreateInfo) return RS_INVALID_ARGS;
    if (!pCmddAllocator) return RS_INVALID_ARGS;

    const RsMallocFun mallocFunc = RESONANCE_GET_MALLOC(pAllocCallbacks);
    *pCmddAllocator = (RsCommandAllocator)mallocFunc(sizeof(RsCommandAllocator));
    (*pCmddAllocator)->flags = pCreateInfo->flags;
    (*pCmddAllocator)->cmdBufferCount = 0;
    (*pCmddAllocator)->pCmdBuffers = NULL;
    return RS_SUCCESS;
}

static void __rsInitCommandAllocator(const RsAllocationCallbacks* pAllocCallbacks, const RsCommandAllocator* const pCmdAllocator)
{
    const RsMallocFun mallocFunc = RESONANCE_GET_MALLOC(pAllocCallbacks);
    const RsCommandAllocator cmdAllocator = *pCmdAllocator;
    if (cmdAllocator->cmdBufferCount == 0 && cmdAllocator->pCmdBuffers == NULL)
    {
        const uint32_t defaultCapacity = 2;
        cmdAllocator->pCmdBuffers = mallocFunc(defaultCapacity * sizeof(RsCommandBuffer_T));
        cmdAllocator->cmdBufferCapacity = defaultCapacity;
    }
}

RsResult rsAllocateCommandBuffers(const RsCommandBufferAllocateInfo* pAllocateInfo, const RsAllocationCallbacks* pAllocCallbacks, RsCommandBuffer* pCmdBuffers)
{
    if (!pAllocateInfo) return RS_INVALID_ARGS;
    if (!pCmdBuffers) return RS_INVALID_ARGS;
    if (!pAllocateInfo->cmdAllocator) return RS_INVALID_ARGS;

    const RsMallocFun mallocFunc = RESONANCE_GET_MALLOC(pAllocCallbacks);
    const RsReallocFun reallocFunc = RESONANCE_GET_REALLOC(pAllocCallbacks);


    const RsCommandAllocator cmdAllocator = pAllocateInfo->cmdAllocator;
    __rsInitCommandAllocator(pAllocCallbacks, &cmdAllocator);

    const uint32_t requestedCount = cmdAllocator->cmdBufferCount + pAllocateInfo->cmdBufferCount;
    if (requestedCount > cmdAllocator->cmdBufferCapacity)
    {
        uint32_t newCapacity = 0;
        do
        {
            newCapacity += newCapacity / 2;
        } while (newCapacity < requestedCount);

        RsCommandBuffer_T* newPlace = reallocFunc(cmdAllocator->pCmdBuffers, newCapacity);
        if (!newPlace) return RS_ERROR;
        cmdAllocator->pCmdBuffers = newPlace;
        cmdAllocator->cmdBufferCapacity = newCapacity;


    }

    return RS_SUCCESS;
}

void rsFreeCommandBuffers(const RsCommandBuffer* pCmdBuffers, uint32_t cmdBufferCount)
{
}

void rsDestroyCommandAllocator(const RsCommandAllocator* pCmdAllocator)
{
}

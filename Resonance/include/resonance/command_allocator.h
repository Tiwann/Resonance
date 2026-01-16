#ifndef RESONANCE_COMMAND_ALLOCATOR_H
#define RESONANCE_COMMAND_ALLOCATOR_H
#include "result.h"
#include "alloc_callbacks.h"
#include <stdint.h>

typedef enum RsCommandAllocatorCreateInfoFlagBits
{
    RS_COMMAND_ALLOCATOR_NONE = 0,
    RS_COMMAND_ALLOCATOR_RESET_COMMAND_BUFFER_BIT = 1 << 0,
} RsCommandAllocatorCreateInfoFlagBits;
typedef uint64_t RsCommandAllocatorCreateInfoFlags;

typedef struct
{
    void* pNext;
    RsCommandAllocatorCreateInfoFlags flags;
} RsCommandAllocatorCreateInfo;

typedef struct RsCommandBuffer_T RsCommandBuffer_T;
typedef RsCommandBuffer_T* RsCommandBuffer;

typedef struct RsCommandAllocator_T
{
    RsCommandAllocatorCreateInfoFlags flags;
    RsCommandBuffer_T* pCmdBuffers;
    uint32_t cmdBufferCount;
    uint32_t cmdBufferCapacity;
} RsCommandAllocator_T, *RsCommandAllocator;

typedef struct RsCommandBufferAllocateInfo
{
    const void* pNext;
    RsCommandAllocator cmdAllocator;
    uint32_t cmdBufferCount;
} RsCommandBufferAllocateInfo;

typedef struct RsDevice_T* RsDevice;

RsResult rsCreateCommandAllocator(RsDevice device, const RsCommandAllocatorCreateInfo* pCreateInfo, const RsAllocationCallbacks* pAllocCallbacks, RsCommandAllocator* pCmddAllocator);
RsResult rsAllocateCommandBuffers(const RsCommandBufferAllocateInfo* pAllocateInfo, const RsAllocationCallbacks* pAllocCallbacks, RsCommandBuffer* pCmdBuffers);
void rsFreeCommandBuffers(const RsCommandBuffer* pCmdBuffers, uint32_t cmdBufferCount);
void rsDestroyCommandAllocator(const RsCommandAllocator* pCmdAllocator);

#endif
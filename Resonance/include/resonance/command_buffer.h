#ifndef RESONANCE_COMMAND_BUFFER_H
#define RESONANCE_COMMAND_BUFFER_H
#include "format.h"
#include "result.h"
#include <stdint.h>


typedef struct RsCommandBuffer_T *RsCommandBuffer;

typedef enum RsCommandType
{
    RS_COMMAND_TYPE_UNKNOWN = 0,
    RS_COMMAND_WRITE_PCM_SAMPLES,
    RS_COMMAND_EXECUTE_COMMAND_BUFFERS,
} RsCommandType;

typedef struct RsCommandWriteSamples
{
    RsAudioFormat format;
    const void* samples;
    uint64_t samplesSize;
} RsCommandWriteSamples;

typedef struct RsCommandExecuteCommandBuffers
{
    RsCommandBuffer* pCmdBuffers;
    uint32_t cmdBufferCount;
} RsCommandExecuteCommandBuffers;

typedef struct RsCommand
{
    RsCommandType type;
    union
    {
        RsCommandWriteSamples writeSamples;
        RsCommandExecuteCommandBuffers executeCmdBuffers;
    } command;
} RsCommand;

typedef enum RsCommandBufferType
{
    RS_COMMAND_BUFFER_TYPE_PRIMARY = 0,
    RS_COMMAND_BUFFER_TYPE_SECONDARY,
} RsCommandBufferType;

typedef enum RsCommandBufferState
{
    RS_COMMAND_BUFFER_STATE_OPENED = 0,
    RS_COMMAND_BUFFER_STATE_CLOSED,
    RS_COMMAND_BUFFER_STATE_ERROR,
} RsCommandBufferState;

typedef struct RsCommandBuffer_T
{
    RsCommandBufferType type;
    RsCommandBufferState state;
    RsCommand* pCmds;
    uint32_t cmdCount;
    uint32_t cmdCapacity;
} RsCommandBuffer_T, *RsCommandBuffer;

typedef struct RsDevice_T* RsDevice;

RsResult rsBeginCommandBuffer(RsCommandBuffer cmdBuffer);
RsResult rsEndCommandBuffer(RsCommandBuffer cmdBuffer);
RsResult rsResetCommandBuffers(RsCommandBuffer* pCmdBuffers, uint32_t cmdBufferCount);
RsResult rsSubmitCommandBuffers(RsDevice device, RsCommandBuffer* pCmdBuffers, uint32_t cmdBufferCount);

void rsCmdWriteSamples(RsCommandBuffer cmdBuffer, const RsCommandWriteSamples* pWriteSamples);
void rsCmdExecuteCommandBuffers(RsCommandBuffer cmdBuffer, RsCommandBuffer* pCmdBuffers, uint32_t cmdBufferCount);


#endif
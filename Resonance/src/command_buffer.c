#include "resonance/command_buffer.h"

#define RS_COMMAND_BUFFER_STATE_GUARD(cmdBuffer) \
    do { \
        if (cmdBuffer->state != RS_COMMAND_BUFFER_STATE_OPENED)\
        { \
            cmdBuffer->state = RS_COMMAND_BUFFER_STATE_ERROR; \
            return; \
        } \
    } while(0)

RsResult rsBeginCommandBuffer(RsCommandBuffer cmdBuffer)
{
    if (!cmdBuffer) return RS_INVALID_ARGS;
    if (cmdBuffer->state != RS_COMMAND_BUFFER_STATE_CLOSED) return RS_COMMAND_BUFFER_INVALID_STATE;
    cmdBuffer->state = RS_COMMAND_BUFFER_STATE_OPENED;
}

RsResult rsEndCommandBuffer(RsCommandBuffer cmdBuffer)
{
    if (!cmdBuffer) return RS_INVALID_ARGS;
    if (cmdBuffer->state != RS_COMMAND_BUFFER_STATE_OPENED) return RS_COMMAND_BUFFER_INVALID_STATE;
    cmdBuffer->state = RS_COMMAND_BUFFER_STATE_OPENED;
}

RsResult rsResetCommandBuffers(RsCommandBuffer* pCmdBuffers, uint32_t cmdBufferCount)
{
    if (!pCmdBuffers) return RS_INVALID_ARGS;
}

RsResult rsSubmitCommandBuffers(RsDevice device, RsCommandBuffer* pCmdBuffers, uint32_t cmdBufferCount)
{
    if (!device) return RS_INVALID_HANDLE;
    if (!pCmdBuffers) return RS_INVALID_ARGS;
    if (cmdBufferCount < 1) return RS_INVALID_ARGS;

    for (uint32_t cmdBufferIndex = 0; cmdBufferIndex < cmdBufferCount; cmdBufferIndex++)
    {
        const RsCommandBuffer cmdBuffer = pCmdBuffers[cmdBufferIndex];
        if (!cmdBuffer) return RS_INVALID_HANDLE;

    }
}

void rsCmdWriteSamples(RsCommandBuffer cmdBuffer, const RsCommandWriteSamples* pWriteSamples)
{
    RS_COMMAND_BUFFER_STATE_GUARD(cmdBuffer);
}

void rsCmdExecuteCommandBuffers(RsCommandBuffer cmdBuffer, RsCommandBuffer* pCmdBuffers, uint32_t cmdBufferCount)
{
    RS_COMMAND_BUFFER_STATE_GUARD(cmdBuffer);
}

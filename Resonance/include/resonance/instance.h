#ifndef RESONANCE_INSTANCE_H
#define RESONANCE_INSTANCE_H
#include "result.h"

typedef enum RsBackend
{
    RS_BACKEND_NULL = 0,
    RS_BACKEND_WASAPI,
    RS_BACKEND_ASIO,
    RS_BACKEND_CORE_AUDIO,
    RS_BACKEND_PULSE_AUDIO,
    RS_BACKEND_PIPE_WIRE,
    RS_BACKEND_DEFAULT,
    RS_BACKEND_COUNT
} RsBackend;

typedef struct
{
    const char* applicationName;
    RsBackend backend;
} RsInstanceCreateInfo;

typedef struct
{
    char* applicationName;
} RsInstance_T, *RsInstance;

#ifndef RESONANCE_NO_PROTOTYPES
typedef struct RsAllocationCallbacks RsAllocationCallbacks;
RsResult rsCreateInstance(const RsInstanceCreateInfo* pCreateInfo, const RsAllocationCallbacks* pAllocCallbacks, RsInstance* pInstance);
void rsDestroyInstance(const RsAllocationCallbacks* pAllocCallbacks, RsInstance instance);
#endif

#endif
#ifndef RESONANCE_DEVICE_H
#define RESONANCE_DEVICE_H
#include "result.h"
#include "alloc_callbacks.h"
#include "physical_device.h"
#include "format.h"

typedef struct RsDevice_T *RsDevice;
typedef RsResult (*RsAudioCallback)(RsDevice device, const void* pInput, void* pOutput, uint64_t frameCount);

typedef struct
{
    RsPhysicalDevice physicalDevice;
    RsAudioFormat audioFormat;
    RsAudioCallback callback;
} RsDeviceCreateInfo;

typedef struct RsDevice_T
{
    RsPhysicalDevice physicalDevice;
    RsAudioFormat format;
    RsAudioCallback callback;
    void* userData;
} RsDevice_T, *RsDevice;


RsResult rsCreateDevice(const RsDeviceCreateInfo* pCreateInfo, const RsAllocationCallbacks* pAllocCallbacks, RsDevice* pDevice);
RsResult rsDeviceSetCallback(RsDevice device, RsAudioCallback callback);
RsResult rsDeviceSetUserData(RsDevice device, void* pUserData);
RsResult rsDeviceGetUserData(RsDevice device, void** pOutUserData);
RsResult rsDeviceStart(RsDevice device);
void rsDeviceStop(RsDevice device);
#endif
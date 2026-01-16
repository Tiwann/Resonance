#include "resonance/device.h"

RsResult rsCreateDevice(const RsDeviceCreateInfo* pCreateInfo, const RsAllocationCallbacks* pAllocCallbacks, RsDevice* pDevice)
{
    return RS_SUCCESS;
}

RsResult rsDeviceSetCallback(RsDevice device, RsAudioCallback callback)
{
    return RS_SUCCESS;
}

RsResult rsDeviceSetUserData(RsDevice device, void* pUserData)
{
    return RS_SUCCESS;
}

RsResult rsDeviceGetUserData(RsDevice device, void** pOutUserData)
{
    return RS_SUCCESS;
}

RsResult rsDeviceStart(RsDevice device)
{
    return RS_SUCCESS;
}

void rsDeviceStop(RsDevice device)
{
}

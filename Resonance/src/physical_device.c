#include "resonance/physical_device.h"
#include <string.h>

RsResult rsEnumeratePhysicalDevices(RsInstance instance, uint32_t* pPhysicalDeviceCount, RsPhysicalDevice* pPhysicalDevices)
{
    if (!instance) return RS_INVALID_ARGS;
    if (!pPhysicalDeviceCount && !pPhysicalDevices) return RS_INVALID_ARGS;

    return RS_SUCCESS;
}

RsResult rsGetPhysicalDeviceProperties(RsPhysicalDevice physicalDevice, RsPhysicalDeviceProperties* pProperties)
{
    if (!physicalDevice) return RS_INVALID_ARGS;
    if (!pProperties) return RS_INVALID_ARGS;
    memcpy(pProperties, &physicalDevice->properties, sizeof(RsPhysicalDeviceProperties));
    return RS_SUCCESS;
}

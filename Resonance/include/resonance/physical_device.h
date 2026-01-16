#ifndef RESONANCE_PHYSICAL_DEVICE_H
#define RESONANCE_PHYSICAL_DEVICE_H
#include "resonance/result.h"
#include "resonance/instance.h"
#include "resonance/format.h"
#include "resonance/bool.h"
#include <stdint.h>

typedef enum RsDeviceTypeFlagBits
{
    RS_DEVICE_TYPE_UNKNOWN = 0,
    RS_DEVICE_TYPE_CAPTURE = 1 << 1,
    RS_DEVICE_TYPE_PLAYBACK = 1 << 2,
} RsDeviceTypeFlagBits;
typedef uint64_t RsDeviceTypeFlags;

typedef struct RsPhysicalDeviceProperties
{
    RsSampleFormat sampleFormats[RS_FORMAT_MAX];
    uint32_t maxSampleRate;
    uint32_t maxChannelCount;
    RsBool32 supportsContiguous;
    RsDeviceTypeFlags deviceTypeFlags;
} RsPhysicalDeviceProperties;

typedef struct RsPhysicalDevice_T
{
    const char* id;
    const char* vendor;
    RsPhysicalDeviceProperties properties;
} RsPhysicalDevice_T, *RsPhysicalDevice;

RsResult rsEnumeratePhysicalDevices(RsInstance instance, uint32_t* pPhysicalDeviceCount, RsPhysicalDevice* pPhysicalDevices);
RsResult rsGetPhysicalDeviceProperties(RsPhysicalDevice physicalDevice, RsPhysicalDeviceProperties* pProperties);
#endif
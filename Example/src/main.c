#include <resonance/resonance.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define CHANNEL_COUNT 2
#define SAMPLE_RATE 44100

static RsInstance gInstance = NULL;
static RsPhysicalDevice gPhysicalDevice = NULL;
static RsDevice gDevice = NULL;
static RsCommandAllocator gCmdAllocator = NULL;
static RsCommandBuffer gCmdBuffer = NULL;
static RsAllocationCallbacks gAllocationCallbacks;

static RsResult audioCallback(RsDevice device, const void* input, void* output, uint64_t frameCount)
{
    if (!device) return RS_INVALID_ARGS;
    // ... Do something with the samples
    return RS_SUCCESS;
}

static void* myMalloc(size_t size)
{
    printf("Allocated %llu bytes", size);
    return malloc(size);
}

static void* myRealloc(void* ptr, size_t size)
{
    printf("Reallocated %llu bytes", size);
    return realloc(ptr, size);
}

static void myFree(void* ptr)
{
    printf("Freed ptr %p", ptr);
    free(ptr);
}

int main(void)
{
    rsCreateAllocationCallbacks(myMalloc, myRealloc, myFree, &gAllocationCallbacks);

    {
        RsInstanceCreateInfo createInfo;
        createInfo.applicationName = "Resonance";
        createInfo.backend = RS_BACKEND_DEFAULT;

        const RsResult result = rsCreateInstance(&createInfo, NULL, &gInstance);
        if (result != RS_SUCCESS)
        {
            fprintf(stderr, "Failed to create Resonance instance!\n");
            return 1;
        }
    }

    uint32_t physicalDevicesCount;
    rsEnumeratePhysicalDevices(gInstance, &physicalDevicesCount, NULL);
    RsPhysicalDevice* physicalDevices = malloc(physicalDevicesCount * sizeof(RsPhysicalDevice));
    rsEnumeratePhysicalDevices(gInstance, &physicalDevicesCount, physicalDevices);

    for (uint32_t i = 0; i < physicalDevicesCount; i++)
    {
        const RsPhysicalDevice physicalDevice = physicalDevices[i];
        RsPhysicalDeviceProperties deviceProperties;
        if (rsGetPhysicalDeviceProperties(physicalDevice, &deviceProperties) != RS_SUCCESS)
            continue;

        if ((deviceProperties.deviceTypeFlags & RS_DEVICE_TYPE_PLAYBACK) == 0)
            continue;

        if (deviceProperties.maxChannelCount >= CHANNEL_COUNT && deviceProperties.maxSampleRate >= SAMPLE_RATE)
            gPhysicalDevice = physicalDevice;
    }

    if (!gPhysicalDevice)
    {
        fprintf(stderr, "Could not find a suitable physical device!\n");
        return 1;
    }

    {
        RsAudioFormat outputFormat;
        outputFormat.channelCount = CHANNEL_COUNT;
        outputFormat.sampleRate = SAMPLE_RATE;
        outputFormat.sampleFormat = RS_FORMAT_S16;
        outputFormat.interleaving = RS_SAMPLES_INTERLEAVED;

        RsDeviceCreateInfo createInfo;
        createInfo.audioFormat = outputFormat;
        createInfo.physicalDevice = gPhysicalDevice;
        createInfo.callback = audioCallback;

        if (rsCreateDevice(&createInfo, &gAllocationCallbacks, &gDevice) != RS_SUCCESS)
        {
            fprintf(stderr, "Failed to create device!\n");
            return 1;
        }

        rsDeviceStart(gDevice);
    }

    {
        RsCommandAllocatorCreateInfo createInfo;
        createInfo.pNext = NULL;
        createInfo.flags = RS_COMMAND_ALLOCATOR_RESET_COMMAND_BUFFER_BIT;
        const RsResult result = rsCreateCommandAllocator(gDevice, &createInfo, &gAllocationCallbacks, &gCmdAllocator);
        if (RS_FAILED(result))
        {
            fprintf(stderr, "Failed to create command allocator!\n");
            return 1;
        }
    }

    {
        RsCommandBufferAllocateInfo allocInfo;
        allocInfo.pNext = NULL;
        allocInfo.cmdAllocator = gCmdAllocator;
        allocInfo.cmdBufferCount = 1;
        const RsResult result = rsAllocateCommandBuffers(&allocInfo, &gAllocationCallbacks, &gCmdBuffer);
        if (RS_FAILED(result))
        {
            fprintf(stderr, "Failed to allocate command buffers!\n");
            return 1;
        }
    }

    // Command recording...
    rsBeginCommandBuffer(gCmdBuffer);
    {
        RsCommandWriteSamples writeSamples;
        rsCmdWriteSamples(gCmdBuffer, &writeSamples);
    }
    rsEndCommandBuffer(gCmdBuffer);

    rsSubmitCommandBuffers(gDevice, &gCmdBuffer, 1);


    return 0;
}
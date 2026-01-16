#ifndef RESONANCE_SAMPLE_FORMAT_H
#define RESONANCE_SAMPLE_FORMAT_H
#include <stdint.h>

typedef enum
{
    RS_FORMAT_UNKNOWN,
    RS_FORMAT_S8,
    RS_FORMAT_U8,
    RS_FORMAT_S16,
    RS_FORMAT_U16,
    RS_FORMAT_S32,
    RS_FORMAT_U32,
    RS_FORMAT_S64,
    RS_FORMAT_U64,
    RS_FORMAT_F32,
    RS_FORMAT_F64,
    RS_FORMAT_MAX
} RsSampleFormat;

typedef enum
{
    RS_SAMPLES_CONTIGUOUS,
    RS_SAMPLES_INTERLEAVED
} RsSampleInterleaving;

typedef struct
{
    RsSampleFormat sampleFormat;
    uint32_t sampleRate;
    uint32_t channelCount;
    RsSampleInterleaving interleaving;
} RsAudioFormat;
#endif
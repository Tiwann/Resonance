#ifndef RESONANCE_RESULT_H
#define RESONANCE_RESULT_H

#define RS_FAILED(result) ((result) != RS_SUCCESS)
#define RS_SUCCEEDED(result) ((result) == RS_SUCCESS)
typedef enum
{
    RS_SUCCESS = 0,
    RS_ERROR,
    RS_INVALID_ARGS,
    RS_INVALID_HANDLE,
    RS_OUT_OF_MEMORY,
    RS_PERMISSION_DENIED,
    RS_COMMAND_BUFFER_INVALID_STATE,
} RsResult;

#endif

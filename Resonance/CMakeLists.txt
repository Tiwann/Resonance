set(RESONANCE_SRC
        src/instance.c
        src/physical_device.c
        src/alloc_callbacks.c
        src/command_allocator.c
        src/command_buffer.c
        src/device.c
)

add_library(resonance ${RESONANCE_SRC})
target_include_directories(resonance PUBLIC include PRIVATE src)
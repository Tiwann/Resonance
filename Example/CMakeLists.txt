set(RESONANCE_EXAMPLE_SRC src/main.c)

add_executable(resonance_example ${RESONANCE_EXAMPLE_SRC})
target_link_libraries(resonance_example PRIVATE resonance)
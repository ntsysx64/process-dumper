cmake_minimum_required(VERSION 3.20)
project(process_dumper LANGUAGES C)

set(CMAKE_C_STANDARD 17)

add_executable(process-dumper
    main.c
    utils/proc/proc.c
    utils/dump/dump.c
    utils/args/args.c
    utils/thread/thread.c
)

target_include_directories(process-dumper PRIVATE ${CMAKE_SOURCE_DIR})
target_compile_options(process-dumper PRIVATE /W4)
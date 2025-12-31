# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0-a4)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(D_Collector C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

add_subdirectory(lib)

# Add executable. Default name is the project name, version 0.1

add_executable(D_Collector D_Collector.c )

pico_set_program_name(D_Collector "D_Collector")
pico_set_program_version(D_Collector "0.1")

# Generate PIO header
pico_generate_pio_header(D_Collector ${CMAKE_CURRENT_LIST_DIR}/blink.pio)

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(D_Collector 0)
pico_enable_stdio_usb(D_Collector 1)

# Add the standard library to the build
target_link_libraries(D_Collector
        pico_stdlib)

# Add the standard include files to the build
target_include_directories(D_Collector PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
)

add_library(FreeRTOS STATIC 
FreeRTOS-Kernel/croutine.c
FreeRTOS-Kernel/event_groups.c
FreeRTOS-Kernel/list.c
FreeRTOS-Kernel/queue.c
FreeRTOS-Kernel/stream_buffer.c
FreeRTOS-Kernel/tasks.c
FreeRTOS-Kernel/timers.c FreeRTOS-Kernel/portable/GCC/ARM_CM0/port.c FreeRTOS-Kernel/portable/MemMang/heap_4.c)

target_include_directories(FreeRTOS PUBLIC FreeRTOS-Kernel/include inc/ FreeRTOS-Kernel/portable/GCC/ARM_CM0)

# Add any user requested libraries
target_link_libraries(D_Collector 
        hardware_i2c
        hardware_uart
        hardware_dma
        hardware_pio
        FreeRTOS
        bmp280
        neogps
        )

pico_add_extra_outputs(D_Collector)


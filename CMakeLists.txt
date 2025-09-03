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
set(picotoolVersion 2.2.0)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico_w CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

# Download freertos not found
if(NOT DEFINED ENV{FREERTOS_KERNEL_PATH})
    # Pull in Fetch module
    include(FetchContent)

    # Set the version to download
    set(FREERTOS_VERSION 11.1.0)

    # Set kernel path var properly
    file(TO_CMAKE_PATH ${USERHOME}/.freertos/FreeRTOS-Kernel-${FREERTOS_VERSION} FREERTOS_KERNEL_PATH)
    message(STATUS "FreeRTOS path: ${FREERTOS_KERNEL_PATH}")

    FetchContent_Populate(
        freertos
        GIT_REPOSITORY https://github.com/FreeRTOS/FreeRTOS-Kernel
        GIT_TAG        V${FREERTOS_VERSION}
        SOURCE_DIR     ${FREERTOS_KERNEL_PATH}
    )
else()
    set(FREERTOS_KERNEL_PATH $ENV{FREERTOS_KERNEL_PATH})
endif()

# Pull in FreeRTOS
include(${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/RP2040/FreeRTOS_Kernel_import.cmake)



project(tarefa3_manoel_serafim C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable. Default name is the project name, version 0.1

add_executable(tarefa3_manoel_serafim tarefa3_manoel_serafim.c wifi_mqtt/connect.c mpu6050/mpu6050.c led/led.c)

pico_set_program_name(tarefa3_manoel_serafim "tarefa3_manoel_serafim")
pico_set_program_version(tarefa3_manoel_serafim "0.1")

# Generate PIO header
pico_generate_pio_header(tarefa3_manoel_serafim ${CMAKE_CURRENT_LIST_DIR}/blink.pio)

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(tarefa3_manoel_serafim 0)
pico_enable_stdio_usb(tarefa3_manoel_serafim 1)

# Add the standard include files to the build
target_include_directories(tarefa3_manoel_serafim PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
)
add_subdirectory(lib/cJSON)

# Linka a lib no executável
target_link_libraries(tarefa3_manoel_serafim
    pico_stdlib
    FreeRTOS-Kernel 
    FreeRTOS-Kernel-Heap4
    hardware_pio
    hardware_adc
    pico_cyw43_arch_lwip_threadsafe_background
    pico_lwip_mqtt
    hardware_i2c
    pico_lwip_sntp
    cjson
)

pico_add_extra_outputs(tarefa3_manoel_serafim)

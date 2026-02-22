cmake_minimum_required(VERSION 3.20)
project(GhostVMManager VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Windows Hypervisor Platform
# WHPX is part of Windows SDK, link directly
# No need to find_library, it's in the SDK

# Compiler settings
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Disable warnings as errors for now
if(MSVC)
    add_compile_options(/W3)  # Warning level 3, but not /WX (warnings as errors)
endif()

# Source files
set(SOURCES
    src/main.cpp
    src/whpx_wrapper.cpp
    # WHPX wrapper - implemented!
    # src/whpx/vcpu.cpp
    # src/whpx/memory.cpp
    # src/whpx/io.cpp
    # Devices
    # src/devices/framebuffer.cpp
    # src/devices/keyboard.cpp
    # src/devices/mouse.cpp
    # gRPC service
    # src/grpc/vm_service.cpp
)

# Executable
add_executable(GhostVMManager ${SOURCES})

# Link libraries
target_link_libraries(GhostVMManager
    PRIVATE
    WinHvPlatform.lib
    # gRPC::grpc++
    # protobuf::libprotobuf
)

# Compiler options
if(MSVC)
    target_compile_options(GhostVMManager PRIVATE /W4 /WX)
else()
    target_compile_options(GhostVMManager PRIVATE -Wall -Wextra -Werror)
endif()

# Install target
install(TARGETS GhostVMManager
    RUNTIME DESTINATION bin
)

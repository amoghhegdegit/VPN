cmake_minimum_required(VERSION 3.16)
project(VPN_CPP VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Set build type if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Compiler-specific options
if(MSVC)
    # Windows-specific settings
    add_compile_options(/W4 /WX- /permissive-)
    add_compile_definitions(_WIN32_WINNT=0x0601)  # Windows 7+
    add_compile_definitions(WIN32_LEAN_AND_MEAN)
    add_compile_definitions(NOMINMAX)
else()
    # GCC/Clang settings
    add_compile_options(-Wall -Wextra -Wpedantic)
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        add_compile_options(-g -O0)
    else()
        add_compile_options(-O3 -DNDEBUG)
    endif()
endif()

# Find required packages
find_package(Threads REQUIRED)

# Platform-specific libraries
if(WIN32)
    set(PLATFORM_LIBS ws2_32 wsock32 iphlpapi)
else()
    set(PLATFORM_LIBS pthread)
endif()

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

# Common source files
set(COMMON_SOURCES
    vpn_common.h
    packet_handler.h
    packet_handler.cpp
    vpn_config.h
    vpn_config.cpp
    encryption.h
    encryption.cpp
    logger.h
    logger.cpp
)

# Server executable
add_executable(vpn_server
    vpn_server.cpp
    ${COMMON_SOURCES}
)

target_link_libraries(vpn_server
    ${PLATFORM_LIBS}
    Threads::Threads
)

# Client executable
add_executable(vpn_client
    vpn_client.cpp
    ${COMMON_SOURCES}
)

target_link_libraries(vpn_client
    ${PLATFORM_LIBS}
    Threads::Threads
)

# Set output directories
set_target_properties(vpn_server vpn_client PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/bin
    RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/bin
)

# Copy configuration files to build directory
configure_file(${CMAKE_SOURCE_DIR}/server.conf ${CMAKE_BINARY_DIR}/bin/server.conf COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/client.conf ${CMAKE_BINARY_DIR}/bin/client.conf COPYONLY)

# Installation rules
install(TARGETS vpn_server vpn_client
    RUNTIME DESTINATION bin
)

install(FILES server.conf client.conf
    DESTINATION etc/vpn
)

# Create package
set(CPACK_PACKAGE_NAME "VPN-CPP")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "A simple VPN implementation in C++")
set(CPACK_PACKAGE_VENDOR "VPN-CPP Project")
set(CPACK_PACKAGE_CONTACT "developer@vpn-cpp.org")

if(WIN32)
    set(CPACK_GENERATOR "ZIP;NSIS")
else()
    set(CPACK_GENERATOR "TGZ;DEB;RPM")
endif()

include(CPack)

# Testing (optional)
enable_testing()

# Test executable for packet handling
add_executable(test_packet_handler
    test_packet_handler.cpp
    packet_handler.cpp
    vpn_common.h
)

target_link_libraries(test_packet_handler
    ${PLATFORM_LIBS}
    Threads::Threads
)

add_test(NAME PacketHandlerTest COMMAND test_packet_handler)

# Test executable for encryption
add_executable(test_encryption
    test_encryption.cpp
    encryption.cpp
    vpn_common.h
)

target_link_libraries(test_encryption
    ${PLATFORM_LIBS}
    Threads::Threads
)

add_test(NAME EncryptionTest COMMAND test_encryption)

# Custom targets for convenience
add_custom_target(run_server
    COMMAND ${CMAKE_BINARY_DIR}/bin/vpn_server
    DEPENDS vpn_server
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    COMMENT "Running VPN Server"
)

add_custom_target(run_client
    COMMAND ${CMAKE_BINARY_DIR}/bin/vpn_client
    DEPENDS vpn_client
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    COMMENT "Running VPN Client"
)

# Print build information
message(STATUS "VPN-CPP Build Configuration:")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Platform: ${CMAKE_SYSTEM_NAME}")
message(STATUS "  Compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "  Install Prefix: ${CMAKE_INSTALL_PREFIX}")
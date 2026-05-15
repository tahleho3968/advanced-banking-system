cmake_minimum_required(VERSION 3.10)
project(AdvancedBankingSystem)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Options
option(BUILD_TESTS "Build unit tests" ON)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/account.cpp
    src/transaction.cpp
    src/loan.cpp
    src/interest.cpp
    src/report.cpp
    src/utils.cpp
    src/main.cpp
)

# Executable
add_executable(banking_system ${SOURCES})

# Tests
if(BUILD_TESTS)
    enable_testing()
    add_executable(test_accounts tests/test_accounts.cpp)
    add_test(NAME AccountTests COMMAND test_accounts)
endif()

# Installation
install(TARGETS banking_system DESTINATION bin)

# CPack for packaging
set(CPACK_PACKAGE_NAME "AdvancedBankingSystem")
set(CPACK_PACKAGE_VERSION "2.0.0")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Advanced Banking Management System")
include(CPack)

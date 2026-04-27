cmake_minimum_required(VERSION 3.15)
cmake_policy(SET CMP0091 NEW)

project(trellis_node VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_JS_INC})

file(GLOB SOURCE_FILES "src/*.cc")

add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES} ${CMAKE_JS_SRC})
set_target_properties(${PROJECT_NAME} PROPERTIES
    PREFIX ""
    SUFFIX ".node"
    OUTPUT_NAME "trellis"
)

# Locate the trellis project root — works from bindings/node/ (source)
# and from apps/vine-web/node_modules/@trellis/node/ (npm install).
set(_trellis_root_candidates
    "${CMAKE_SOURCE_DIR}/../.."
    "${CMAKE_SOURCE_DIR}/../../../../.."
)
foreach(_cand ${_trellis_root_candidates})
    if(EXISTS "${_cand}/libtrellis/include/trellis/trellis.h")
        get_filename_component(TRELLIS_PROJECT_ROOT "${_cand}" ABSOLUTE)
        break()
    endif()
endforeach()

if(NOT TRELLIS_PROJECT_ROOT)
    message(FATAL_ERROR "Cannot locate trellis project root from ${CMAKE_SOURCE_DIR}")
endif()

target_include_directories(${PROJECT_NAME} PRIVATE
    ${TRELLIS_PROJECT_ROOT}/libtrellis/include
)

find_library(TRELLIS_LIB trellis
    PATHS ${TRELLIS_PROJECT_ROOT}/build/libtrellis
          ${TRELLIS_PROJECT_ROOT}/libtrellis/build
          ${TRELLIS_PROJECT_ROOT}/build
    NO_DEFAULT_PATH
)
if(NOT TRELLIS_LIB)
    find_library(TRELLIS_LIB trellis)
endif()

if(TRELLIS_LIB)
    target_link_libraries(${PROJECT_NAME} PRIVATE ${TRELLIS_LIB})
    # libtrellis depends on liboqs, libsodium, libuv, openssl, math
    find_library(OQS_LIB oqs
        PATHS ${TRELLIS_PROJECT_ROOT}/build/_deps/liboqs-build/lib
        NO_DEFAULT_PATH)
    find_library(UV_LIB uv_a
        PATHS ${TRELLIS_PROJECT_ROOT}/build/_deps/libuv-build
        NO_DEFAULT_PATH)
    find_library(TINYCBOR_LIB tinycbor
        PATHS ${TRELLIS_PROJECT_ROOT}/build
        NO_DEFAULT_PATH)
    find_library(MSGPACK_LIB msgpack-c
        PATHS ${TRELLIS_PROJECT_ROOT}/build/_deps/msgpack_c-build
        NO_DEFAULT_PATH)
    find_library(MBEDTLS_LIB mbedtls
        PATHS ${TRELLIS_PROJECT_ROOT}/build/_deps/mbedtls-build/library
        NO_DEFAULT_PATH)
    find_library(MBEDX509_LIB mbedx509
        PATHS ${TRELLIS_PROJECT_ROOT}/build/_deps/mbedtls-build/library
        NO_DEFAULT_PATH)
    find_library(MBEDCRYPTO_LIB mbedcrypto
        PATHS ${TRELLIS_PROJECT_ROOT}/build/_deps/mbedtls-build/library
        NO_DEFAULT_PATH)
    find_library(P256M_LIB p256m
        PATHS ${TRELLIS_PROJECT_ROOT}/build/_deps/mbedtls-build/3rdparty/p256-m
        NO_DEFAULT_PATH)
    find_library(EVEREST_LIB everest
        PATHS ${TRELLIS_PROJECT_ROOT}/build/_deps/mbedtls-build/3rdparty/everest
        NO_DEFAULT_PATH)
    if(OQS_LIB)
        target_link_libraries(${PROJECT_NAME} PRIVATE ${OQS_LIB})
    endif()
    if(UV_LIB)
        target_link_libraries(${PROJECT_NAME} PRIVATE ${UV_LIB})
    endif()
    if(TINYCBOR_LIB)
        target_link_libraries(${PROJECT_NAME} PRIVATE ${TINYCBOR_LIB})
    endif()
    if(MSGPACK_LIB)
        target_link_libraries(${PROJECT_NAME} PRIVATE ${MSGPACK_LIB})
    endif()
    if(MBEDTLS_LIB)
        target_link_libraries(${PROJECT_NAME} PRIVATE ${MBEDTLS_LIB})
    endif()
    if(MBEDX509_LIB)
        target_link_libraries(${PROJECT_NAME} PRIVATE ${MBEDX509_LIB})
    endif()
    if(MBEDCRYPTO_LIB)
        target_link_libraries(${PROJECT_NAME} PRIVATE ${MBEDCRYPTO_LIB})
    endif()
    if(P256M_LIB)
        target_link_libraries(${PROJECT_NAME} PRIVATE ${P256M_LIB})
    endif()
    if(EVEREST_LIB)
        target_link_libraries(${PROJECT_NAME} PRIVATE ${EVEREST_LIB})
    endif()
    find_package(PkgConfig QUIET)
    if(PkgConfig_FOUND)
        pkg_check_modules(SODIUM IMPORTED_TARGET libsodium)
        if(SODIUM_FOUND)
            target_link_libraries(${PROJECT_NAME} PRIVATE PkgConfig::SODIUM)
        endif()
    endif()
    find_package(OpenSSL QUIET)
    if(OpenSSL_FOUND)
        target_link_libraries(${PROJECT_NAME} PRIVATE OpenSSL::SSL OpenSSL::Crypto)
    endif()
    target_link_libraries(${PROJECT_NAME} PRIVATE m pthread)
    target_include_directories(${PROJECT_NAME} PRIVATE
        ${TRELLIS_PROJECT_ROOT}/build/_deps/liboqs-build/include)
else()
    message(WARNING "libtrellis not found — linking will be deferred to install time")
    target_link_libraries(${PROJECT_NAME} PRIVATE trellis)
endif()

execute_process(
    COMMAND node -p "require('node-addon-api').include"
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    OUTPUT_VARIABLE NODE_ADDON_API_DIR
    OUTPUT_STRIP_TRAILING_WHITESPACE
)
string(REPLACE "\"" "" NODE_ADDON_API_DIR ${NODE_ADDON_API_DIR})
target_include_directories(${PROJECT_NAME} PRIVATE ${NODE_ADDON_API_DIR})

target_compile_definitions(${PROJECT_NAME} PRIVATE NAPI_VERSION=8)

target_link_libraries(${PROJECT_NAME} PRIVATE ${CMAKE_JS_LIB})

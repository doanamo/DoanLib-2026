cmake_minimum_required(VERSION 4.1)

# ============================================================================ #
#   Project                                                                    #
# ============================================================================ #

project(DoanLib
  VERSION 0.1.0
  DESCRIPTION "Personal C library for building real-time applications and tools"
  LANGUAGES C
)

# ============================================================================ #
#   Configuration                                                              #
# ============================================================================ #

set(CMAKE_C_STANDARD 23 CACHE INTERNAL "")
set(CMAKE_C_STANDARD_REQUIRED OFF CACHE INTERNAL "")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "")

set(CMAKE_CONFIGURATION_TYPES "Debug;Develop;Release")
set(CMAKE_C_FLAGS_DEVELOP "${CMAKE_C_FLAGS_RELWITHDEBINFO_INIT}" CACHE INTERNAL "")
set(CMAKE_STATIC_LINKER_FLAGS_DEVELOP "${CMAKE_STATIC_LINKER_FLAGS_RELWITHDEBINFO_INIT}" CACHE INTERNAL "")
set(CMAKE_SHARED_LINKER_FLAGS_DEVELOP "${CMAKE_SHARED_LINKER_FLAGS_RELWITHDEBINFO_INIT}" CACHE INTERNAL "")
set(CMAKE_EXE_LINKER_FLAGS_DEVELOP "${CMAKE_EXE_LINKER_FLAGS_RELWITHDEBINFO_INIT}" CACHE INTERNAL "")
set(CMAKE_RC_FLAGS_DEVELOP "${CMAKE_RC_FLAGS_RELWITHDEBINFO_INIT}" CACHE INTERNAL "")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}" CACHE INTERNAL "")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}" CACHE_INTERNAL "")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}" CACHE INTERNAL "")

function(dn_target_setup TARGET)
  target_compile_definitions(${TARGET} PRIVATE
    DN_CONFIG_DEBUG=$<CONFIG:Debug>
    DN_CONFIG_DEVELOP=$<CONFIG:Develop>
    DN_CONFIG_RELEASE=$<CONFIG:Release>
    DN_BUILD_PROJECT_DIR="${PROJECT_SOURCE_DIR}/"
    DN_BUILD_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/"
    DN_BUILD_BINARY_DIR="${CMAKE_CURRENT_BINARY_DIR}/"
  )

  target_compile_options(${TARGET} PRIVATE
    # Additional warnings.
    -Wall
    -Wextra
    -Wconversion
    -Wstrict-aliasing

    # Always produce debug symbols.
    -g

    # Additional optimizations.
    $<$<CONFIG:Development>:-flto=thin>
    $<$<CONFIG:Release>:-flto=full>
    -fstrict-aliasing
    -ffast-math
  )

  target_link_options(${TARGET} PRIVATE
    # Always produce debug symbols.
    -g

    # Additional optimizations.
    $<$<CONFIG:Development>:-flto=thin>
    $<$<CONFIG:Release>:-flto=full>
  )

  if(LINUX)
    target_compile_definitions(${TARGET} PRIVATE
      DN_PLATFORM_LINUX=$<PLATFORM_ID:Linux>
    )
  elseif(WIN32)
    target_compile_definitions(${TARGET} PRIVATE
      DN_PLATFORM_WINDOWS=$<PLATFORM_ID:Windows>
      _CRT_SECURE_NO_WARNINGS
    )

    target_link_options(${TARGET} PRIVATE
      # Keep standard main entry.
      LINKER:/ENTRY:mainCRTStartup
    )

    set_target_properties(${TARGET} PROPERTIES
      # Hide console window in Release configuration.
      WIN32_EXECUTABLE $<CONFIG:Release>
    )

    set_property(TARGET ${TARGET} PROPERTY
      # Enable debug CRT runtime in Debug configuration only.
      MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
    )
  endif()
endfunction()


# ============================================================================ #
#   Library                                                                    #
# ============================================================================ #

set(SOURCE_FILES
  "src/memory/memory.c"
  "src/memory/malloc.c"
  "src/memory/virtual.c"
  "src/memory/large.c"
  "src/memory/arena.c"
  "src/memory/temp.c"
  "src/string/string.c"
  "src/string/view.c"
  "src/structs/array.c"
  "src/structs/bitfield.c"
  "src/utility/file.c"
  "src/system/system.c"
  "src/system/window.c"
  "src/raster/raster.c"
  "src/shared.c"
  "src/main.c"
  "src/app.c"
)

if(UNIX)
  list(APPEND SOURCE_FILES
    "src/system/window_x11.c"
  )
elseif(WIN32)
  list(APPEND SOURCE_FILES
    "src/system/window_win32.c"
  )
endif()

add_library(DoanLib STATIC ${SOURCE_FILES})
target_include_directories(DoanLib PRIVATE "src/")
target_include_directories(DoanLib PUBLIC "include/")
dn_target_setup(DoanLib)

# ============================================================================ #
#   Tests
# ============================================================================ #

include(CTest)
add_subdirectory(tests)

# ============================================================================ #
#   Example                                                                    #
# ============================================================================ #

add_subdirectory(example)

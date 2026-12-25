# Used by CMakePresets.json. Explicit -D compiler paths take precedence.
if(CMAKE_HOST_WIN32)
    find_program(_engine_clang_cl NAMES clang-cl
        HINTS "$ENV{VSINSTALLDIR}/VC/Tools/Llvm/x64/bin"
              "$ENV{ProgramFiles}/Microsoft Visual Studio/18/Community/VC/Tools/Llvm/x64/bin"
        REQUIRED)
    set(CMAKE_C_COMPILER "${_engine_clang_cl}" CACHE FILEPATH "C compiler")
    set(CMAKE_CXX_COMPILER "${_engine_clang_cl}" CACHE FILEPATH "C++ compiler")
elseif(CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux")
    # CachyOS and Debian install versioned LLVM tools outside the default PATH.
    set(_engine_llvm_dirs /usr/lib/llvm23/bin /usr/lib/llvm-23/bin /usr/lib/llvm22/bin /usr/lib/llvm-22/bin)
    find_program(CMAKE_C_COMPILER NAMES clang-23 clang-22 clang HINTS ${_engine_llvm_dirs} REQUIRED)
    # Look beside the C driver first. Some distributions only provide an unversioned clang++.
    get_filename_component(_engine_llvm_bin "${CMAKE_C_COMPILER}" DIRECTORY)
    string(REGEX MATCH "-[0-9]+$" _engine_clang_suffix "${CMAKE_C_COMPILER}")
    find_program(CMAKE_CXX_COMPILER NAMES "clang++${_engine_clang_suffix}" clang++
        NAMES_PER_DIR HINTS "${_engine_llvm_bin}" ${_engine_llvm_dirs} REQUIRED)
    unset(_engine_clang_suffix)
    unset(_engine_llvm_bin)
    unset(_engine_llvm_dirs)
endif()

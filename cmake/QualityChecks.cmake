include_guard(GLOBAL)
option(ENGINE_ENABLE_CLANG_TIDY "Run clang-tidy on every Engine3D build" ON)

option(ENGINE_LOG_COLOR "Request ANSI color in build output" ON)
option(ENGINE_LOG_COMPACT "Show a compact quality log and keep the raw diagnostics on disk" ON)
option(ENGINE_LOG_HINTS "Explain the first occurrence of common checks" ON)

function(engine_check_llvm_tool executable expected_major)
    execute_process(COMMAND "${executable}" --version
        OUTPUT_VARIABLE version OUTPUT_STRIP_TRAILING_WHITESPACE
        COMMAND_ERROR_IS_FATAL ANY)
    string(REGEX MATCH "[Vv]ersion ([0-9]+)" match "${version}")
    if(NOT match OR CMAKE_MATCH_1 LESS 22 OR
       (CMAKE_SYSTEM_NAME STREQUAL "Linux" AND NOT CMAKE_MATCH_1 EQUAL expected_major))
        message(FATAL_ERROR "Select LLVM ${expected_major} tools for Clang ${CMAKE_CXX_COMPILER_VERSION}. "
            "Found ${executable}: ${version}")
    endif()
endfunction()

function(engine_add_quality_checks target)
    get_filename_component(llvm_bin "${CMAKE_CXX_COMPILER}" DIRECTORY)
    string(REGEX MATCH "^[0-9]+" llvm_major "${CMAKE_CXX_COMPILER_VERSION}")
    if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        string(REGEX MATCH "^[0-9]+" c_major "${CMAKE_C_COMPILER_VERSION}")
        if(llvm_major LESS 22 OR NOT CMAKE_C_COMPILER_ID STREQUAL "Clang" OR NOT c_major EQUAL llvm_major)
            message(FATAL_ERROR "Use matching Clang and Clang++ versions (22 or newer) in a fresh build directory.")
        endif()
    endif()
    find_program(CLANG_FORMAT_EXE NAMES clang-format-${llvm_major} clang-format
        NAMES_PER_DIR HINTS "${llvm_bin}" REQUIRED)
    find_program(ENGINE_CLANG_TIDY_EXECUTABLE NAMES clang-tidy-${llvm_major} clang-tidy
        NAMES_PER_DIR HINTS "${llvm_bin}")
    if(ENGINE_ENABLE_CLANG_TIDY AND NOT ENGINE_CLANG_TIDY_EXECUTABLE)
        message(FATAL_ERROR "clang-tidy is required. Set ENGINE_CLANG_TIDY_EXECUTABLE to its full path.")
    endif()
    engine_check_llvm_tool("${CLANG_FORMAT_EXE}" "${llvm_major}")
    if(ENGINE_ENABLE_CLANG_TIDY)
        engine_check_llvm_tool("${ENGINE_CLANG_TIDY_EXECUTABLE}" "${llvm_major}")
    endif()

    if(ENGINE_LOG_COLOR)
        if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
            target_compile_options(${target} PRIVATE /clang:-fcolor-diagnostics /clang:-fansi-escape-codes)
        else()
            target_compile_options(${target} PRIVATE -fcolor-diagnostics)
        endif()
    endif()

    set(log_runner "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/BuildLog/Run.cmake")
    # Keep Ninja's failed-command line short, even with many source files.
    # Bracket arguments preserve spaces and Windows paths in the generated settings.
    set(engine_inputs "${ARGN}")
    file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/EngineLogConfig.cmake" CONTENT [=[
set(source_root [==[@CMAKE_CURRENT_SOURCE_DIR@]==])
set(inputs [==[@engine_inputs@]==])
set(format_tool [==[@CLANG_FORMAT_EXE@]==])
set(tidy_tool [==[@ENGINE_CLANG_TIDY_EXECUTABLE@]==])
set(tidy_enabled @ENGINE_ENABLE_CLANG_TIDY@)
set(strict @ENGINE_WARNINGS_AS_ERRORS@)
set(colored @ENGINE_LOG_COLOR@)
set(compact @ENGINE_LOG_COMPACT@)
set(show_hints @ENGINE_LOG_HINTS@)
set(profile [==[@CMAKE_BUILD_TYPE@]==])
]=] @ONLY)

    # The console pool preserves output when Ninja is launched by an IDE.
    add_custom_target(EngineChecks
        COMMAND "${CMAKE_COMMAND}" -Dscope=checks -P "${log_runner}"
        WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
        COMMENT "Engine3D | Checking project sources"
        USES_TERMINAL VERBATIM)
    add_dependencies(${target} EngineChecks)

    add_custom_target(CheckCodeStyle
        COMMAND "${CMAKE_COMMAND}" -Dscope=format -P "${log_runner}"
        WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
        COMMENT "Engine3D | Checking formatting"
        USES_TERMINAL VERBATIM)
    add_custom_target(FormatCode
        COMMAND "${CLANG_FORMAT_EXE}" --style=file -i ${ARGN}
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        COMMENT "Formatting Engine3D sources in place"
        VERBATIM)
    if(ENGINE_CLANG_TIDY_EXECUTABLE)
        add_custom_target(AnalyzeCode
            COMMAND "${CMAKE_COMMAND}" -Dscope=analysis -P "${log_runner}"
            WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
            COMMENT "Engine3D | Analyzing C++"
            USES_TERMINAL VERBATIM)
    endif()
    message(STATUS "Engine3D clang-format: ${CLANG_FORMAT_EXE}")
    message(STATUS "Engine3D clang-tidy: ${ENGINE_CLANG_TIDY_EXECUTABLE}")
endfunction()

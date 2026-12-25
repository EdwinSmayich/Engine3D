include_guard(GLOBAL)
option(ENGINE_ENABLE_SANITIZERS "Instrument Engine3D for runtime checks" OFF)

function(engine_enable_sanitizers target)
    if(NOT ENGINE_ENABLE_SANITIZERS)
        return()
    endif()

    if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
        target_compile_options(${target} PRIVATE /fsanitize=address /clang:-fno-omit-frame-pointer)
        # Ninja calls link.exe or lld-link directly. Supply clang-cl's ASan runtime.
        execute_process(
            COMMAND "${CMAKE_CXX_COMPILER}" /nologo /clang:--print-runtime-dir
            OUTPUT_VARIABLE runtime_dir OUTPUT_STRIP_TRAILING_WHITESPACE
            COMMAND_ERROR_IS_FATAL ANY)
        file(TO_CMAKE_PATH "${runtime_dir}" runtime_dir)
        set(runtime_dirs "${runtime_dir}" "${runtime_dir}/../x86_64-pc-windows-msvc"
            "$ENV{VCToolsInstallDir}/lib/x64")
        set(runtime_name clang_rt.asan_dynamic-x86_64)
        set(thunk_name clang_rt.asan_dynamic_runtime_thunk-x86_64)
        foreach(dir IN LISTS runtime_dirs)
            if(EXISTS "${dir}/clang_rt.asan_dynamic_runtime_thunk-x86_64.lib")
                target_link_directories(${target} BEFORE PRIVATE "${dir}")
                break()
            elseif(EXISTS "${dir}/clang_rt.asan_dynamic_runtime_thunk.lib")
                target_link_directories(${target} BEFORE PRIVATE "${dir}")
                set(runtime_name clang_rt.asan_dynamic)
                set(thunk_name clang_rt.asan_dynamic_runtime_thunk)
                break()
            endif()
        endforeach()
        target_link_libraries(${target} PRIVATE "${runtime_name}.lib")
        target_link_options(${target} PRIVATE /INCREMENTAL:NO
            /INCLUDE:__asan_seh_interceptor "/WHOLEARCHIVE:${thunk_name}.lib")
        find_file(ENGINE_ASAN_DLL NAMES "${runtime_name}.dll"
            HINTS ${runtime_dirs} "$ENV{VCToolsInstallDir}/bin/Hostx64/x64" ENV PATH)
        if(ENGINE_ASAN_DLL)
            add_custom_command(TARGET ${target} POST_BUILD
                COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                        "${ENGINE_ASAN_DLL}" "$<TARGET_FILE_DIR:${target}>"
                VERBATIM)
        else()
            message(STATUS "Ensure ${runtime_name}.dll is on PATH when running the ASan build.")
        endif()
    elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        target_compile_options(${target} PRIVATE
            -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
        target_link_options(${target} PRIVATE -fsanitize=address,undefined)
    else()
        message(FATAL_ERROR "Supported sanitizers require Linux Clang or Windows clang-cl.")
    endif()
endfunction()

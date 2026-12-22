include_guard(GLOBAL)
option(ENGINE_WARNINGS_AS_ERRORS "Fail on compiler, analysis and formatting warnings" OFF)

function(engine_enable_strict_options target)
    set(flags
        -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion
        -Wdouble-promotion -Wold-style-cast -Wcast-align -Wcast-qual
        -Wnon-virtual-dtor -Woverloaded-virtual -Wsuggest-override
        -Wzero-as-null-pointer-constant -Wswitch-default -Wswitch-enum
        -Wshadow-all -Wmissing-prototypes -Wunreachable-code -Wextra-semi
        -Wformat=2 -Wundef -Wvla -Wunsafe-buffer-usage -Wfloat-equal
        -Wglobal-constructors -Wexit-time-destructors -Wthread-safety
        -Wrange-loop-analysis -Wpessimizing-move -Wredundant-move
        -Wself-assign -Wself-move -Wdeprecated-copy-with-dtor
        -Werror=uninitialized -Werror=conditional-uninitialized
        -Werror=return-type -Werror=return-stack-address
        -Werror=delete-non-virtual-dtor -Werror=array-bounds
        -Werror=format -Werror=null-dereference -Werror=reorder-ctor
        -Werror=implicit-fallthrough -Werror=vla
        -fdiagnostics-show-option -fdiagnostics-show-category=none
        -fdiagnostics-format=clang -ftemplate-backtrace-limit=5 -ferror-limit=25
    )
    if(ENGINE_WARNINGS_AS_ERRORS)
        list(APPEND flags -Werror)
    endif()
    if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
        list(TRANSFORM flags PREPEND "/clang:")
        target_compile_options(${target} PRIVATE /EHsc /GR /utf-8)
    else()
        target_compile_options(${target} PRIVATE -fexceptions -frtti)
    endif()
    target_compile_options(${target} PRIVATE ${flags})
endfunction()

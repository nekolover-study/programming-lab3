if(NOT BUILD_TESTING OR NOT CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    message(FATAL_ERROR "Coverage requires GCC and BUILD_TESTING=ON")
endif()

find_package(Python3 REQUIRED COMPONENTS Interpreter)
find_program(GCOV NAMES gcov REQUIRED)
execute_process(COMMAND "${Python3_EXECUTABLE}" -m gcovr --version
                COMMAND_ERROR_IS_FATAL ANY)
set(LR3_REPORTS_ROOT "${CMAKE_CURRENT_BINARY_DIR}" CACHE PATH "Directory for HTML reports")

add_custom_target(coverage)
function(add_report suite suffix)
    set(target "lr3_${suite}")
    set(profile "${CMAKE_CURRENT_BINARY_DIR}/CMakeFiles/${target}.dir")
    set(out "${LR3_REPORTS_ROOT}/build_${suffix}")
    target_compile_options(${target} PRIVATE -g -O0 --coverage)
    target_link_options(${target} PRIVATE --coverage)

    add_custom_target(coverage_${suite}
        DEPENDS ${target}
        COMMAND "${CMAKE_COMMAND}" "-DPROFILE=${profile}"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/ResetCoverage.cmake"
        COMMAND "${CMAKE_CTEST_COMMAND}" --test-dir "${CMAKE_CURRENT_BINARY_DIR}"
                --verbose --no-tests=error -R "^${suite}$"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${out}"
        COMMAND "${Python3_EXECUTABLE}" -m gcovr
                --root . --filter "include/adt/" --merge-lines
                --gcov-executable "${GCOV}"
                --html-details "${out}/coverage_${suffix}.html"
                --html-single-page=static --html-self-contained
                --json-summary "${out}/summary.json"
                --print-summary --fail-under-line 85 "${profile}"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        VERBATIM USES_TERMINAL
    )
    add_dependencies(coverage coverage_${suite})
endfunction()

add_report(google_test gtest)
add_report(boost_test boost)
add_report(catch2 catch)

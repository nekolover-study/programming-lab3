find_package(GTest REQUIRED)
find_package(Catch2 3 CONFIG REQUIRED)
set(Boost_USE_STATIC_LIBS ON)
find_package(Boost REQUIRED COMPONENTS unit_test_framework)

# Один набор сценариев во всех трёх фреймворках.
function(add_suite name adapter framework)
    set(target "lr3_${name}")
    add_executable(${target} tests/tests.cpp)
    target_compile_definitions(${target} PRIVATE "${adapter}")
    target_link_libraries(${target} PRIVATE adt ${framework})
    # Тесты сериализации пишут одноимённые файлы в разные каталоги.
    set(work "${CMAKE_CURRENT_BINARY_DIR}/runs/${name}")
    file(MAKE_DIRECTORY "${work}")
    add_test(NAME ${name} COMMAND ${target} WORKING_DIRECTORY "${work}")
endfunction()

add_suite(google_test LR3_GTEST GTest::gtest_main)
add_suite(boost_test LR3_BOOST Boost::unit_test_framework)
add_suite(catch2 LR3_CATCH2 Catch2::Catch2WithMain)

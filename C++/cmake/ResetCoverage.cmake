# Перед прогоном очищаем только счётчики выбранной тестовой цели.
if(NOT PROFILE MATCHES "/CMakeFiles/lr3_(google_test|boost_test|catch2)\\.dir$")
    message(FATAL_ERROR "Unexpected profile directory")
endif()
file(GLOB_RECURSE data "${PROFILE}/*.gcda")
if(data)
    file(REMOVE ${data})
endif()

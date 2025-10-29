# CMakeList.txt: проект CMake для homework27; включите исходный код и определения,
# укажите здесь логику для конкретного проекта.
#

# Добавьте источник в исполняемый файл этого проекта.
add_executable (homework27 "homework27.cpp" "homework27.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET homework27 PROPERTY CXX_STANDARD 20)
endif()

# TODO: Добавьте тесты и целевые объекты, если это необходимо.

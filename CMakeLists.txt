cmake_minimum_required(VERSION 3.16)
project(hft_gui LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Qt5 packages
find_package(Qt5 REQUIRED COMPONENTS Widgets Charts Core Gui)

# Source files
set(SOURCES
    src/main.cpp
    src/gui_main.cpp
    src/orderbook.cpp
    src/matcher.cpp
    src/generators.cpp
    src/candles.cpp
    src/strategy.cpp
)

set(HEADERS
    src/gui_main.h
    src/orderbook.h
    src/matcher.h
    src/generators.h
    src/candles.h
    src/strategy.h
)

# Create executable
add_executable(hft_gui ${SOURCES} ${HEADERS})

# Link Qt5
target_link_libraries(hft_gui Qt5::Widgets Qt5::Charts Qt5::Core Qt5::Gui)

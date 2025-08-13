cmake_minimum_required(VERSION 3.10)
project(MeuProjetoQt VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Disable testing frameworks
set(BUILD_TESTING OFF)
set(CMAKE_DISABLE_TESTING ON)

# Habilita MOC/UIC automáticos
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

# Detecta Qt6 primeiro; se não, Qt5
find_package(Qt6 COMPONENTS Widgets Charts QUIET)
if(Qt6_FOUND)
    set(QT_LIBS Qt6::Widgets Qt6::Charts)
else()
    find_package(Qt5 COMPONENTS Widgets Charts REQUIRED)
    set(QT_LIBS Qt5::Widgets Qt5::Charts)
endif()

# Fontes
set(SOURCES
        src/main.cpp
        src/janela.cpp
        src/formwindow.cpp
)

set(HEADERS
        src/janela.h
        src/formwindow.h
)

add_executable(simulador_reservatorio ${SOURCES} ${HEADERS})
target_link_libraries(simulador_reservatorio ${QT_LIBS})

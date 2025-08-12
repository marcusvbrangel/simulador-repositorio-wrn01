
#--------------------------------------------------------------------------------------

#cmake_minimum_required(VERSION 3.16)
#
#project(SimuladorReservatorioQt LANGUAGES CXX)
#
#set(CMAKE_CXX_STANDARD 17)
#set(CMAKE_CXX_STANDARD_REQUIRED ON)
#
#find_package(Qt6 COMPONENTS Core Widgets REQUIRED)
#
#add_executable(simulador_reservatorio
#        src/main.cpp
#        src/formwindow.cpp
#        src/formwindow.h
#)
#
#target_link_libraries(simulador_reservatorio PRIVATE Qt6::Core Qt6::Widgets)



#--------------------------------------------------------------------------------------

#
#cmake_minimum_required(VERSION 3.16)
#
#project(SimuladorReservatorioQt LANGUAGES CXX)
#
#set(CMAKE_CXX_STANDARD 17)
#set(CMAKE_CXX_STANDARD_REQUIRED ON)
#
## Habilita as automações do Qt/CMake para gerar o MOC (necessário para Q_OBJECT)
#set(CMAKE_AUTOMOC ON)
#set(CMAKE_AUTOUIC ON)
#set(CMAKE_AUTORCC ON)
#
#find_package(Qt6 COMPONENTS Core Widgets REQUIRED)
#
#add_executable(simulador_reservatorio
#        src/main.cpp
#        src/formwindow.cpp
#        src/formwindow.h
#)
#
#target_link_libraries(simulador_reservatorio PRIVATE Qt6::Core Qt6::Widgets)
#


#--------------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.16)

project(SimuladorReservatorioQt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Habilita AUTOMOC/AUTOUIC/AUTORCC (necessário para classes com Q_OBJECT)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 COMPONENTS Core Widgets REQUIRED)

add_executable(simulador_reservatorio
        src/main.cpp
        src/formwindow.cpp
        src/formwindow.h
        src/janela.cpp
        src/janela.h
)

target_link_libraries(simulador_reservatorio PRIVATE Qt6::Core Qt6::Widgets)














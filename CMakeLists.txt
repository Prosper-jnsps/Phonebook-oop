
cmake_minimum_required(VERSION 3.16)

project(PhonebookOOP LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(phonebook
    src/main.cpp
    src/Contact.cpp
    include/Contact.h
    include/PhoneNumber.h
    include/ContactValidator.h
    src/ContactValidator.cpp
    include/IContactRepository.h
    storage/FileContactRepository.h
    storage/FileContactRepository.cpp
    include/ContactService.h
    src/ContactService.cpp
    ui/ConsoleUI.h
    ui/ConsoleUI.cpp




)

target_include_directories(phonebook PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/storage
    ${CMAKE_CURRENT_SOURCE_DIR}/ui
)

# Задача 2 — Графический интерфейс Qt
find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)



add_executable(phonebook_gui
    src/gui_main.cpp
    ui/MainWindow.h
    ui/MainWindow.cpp

    src/Contact.cpp
    src/ContactValidator.cpp
    src/ContactService.cpp
    storage/FileContactRepository.cpp
    ui/ContactDialog.h
    ui/ContactDialog.cpp
    storage/PostgresContactRepository.h
    storage/PostgresContactRepository.cpp
)

target_include_directories(phonebook_gui PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/storage
    ${CMAKE_CURRENT_SOURCE_DIR}/ui
)

target_link_libraries(phonebook_gui PRIVATE
    Qt6::Widgets
    Qt6::Sql
)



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

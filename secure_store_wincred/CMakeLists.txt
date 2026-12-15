cmake_minimum_required(VERSION 3.16)
project(secure_store_wincred CXX)

add_library(secure_store_wincred SHARED store.cpp store.h platform.h _factory.cpp secure_store_wincred.def)
target_include_directories(secure_store_wincred PRIVATE ../../../source/app)
target_link_libraries(secure_store_wincred PRIVATE acme apex advapi32 credui bcrypt shell32)

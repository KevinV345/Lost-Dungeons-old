cmake_minimum_required(VERSION 3.4.1)

add_library(
        native-lib

        SHARED

        native-lib.cpp )

set(NATIVE_LIB native-lib)
set(JNI_FOLDER ${CMAKE_CURRENT_SOURCE_DIR}/..)
include(allegro.cmake)
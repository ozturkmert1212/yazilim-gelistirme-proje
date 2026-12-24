cmake_minimum_required(VERSION 3.20)
project(depo_takip CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(cekirdek
  src/alfabe.cpp
  src/para.cpp
  src/tarih.cpp
  src/urun.cpp
  src/gida_urunu.cpp
  src/elektronik_urun.cpp
  src/temizlik_urunu.cpp
  src/depo.cpp
)
target_include_directories(cekirdek PUBLIC include)
if(MSVC)
  target_compile_options(cekirdek PUBLIC /W4 /utf-8)
else()
  target_compile_options(cekirdek PUBLIC -Wall -Wextra)
endif()

add_executable(uygulama src/main.cpp)
target_link_libraries(uygulama PRIVATE cekirdek)

enable_testing()
add_executable(testler tests/testler.cpp)
target_link_libraries(testler PRIVATE cekirdek)
add_test(NAME tum_testler COMMAND testler)

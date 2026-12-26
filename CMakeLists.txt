cmake_minimum_required(VERSION 3.20)
project(notdefteri CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB CEKIRDEK_KAYNAKLARI CONFIGURE_DEPENDS src/*.cpp)
list(REMOVE_ITEM CEKIRDEK_KAYNAKLARI ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp)

# main.cpp hariç her şey: hem uygulama hem testler aynı sınıfları kullanır
add_library(cekirdek ${CEKIRDEK_KAYNAKLARI})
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

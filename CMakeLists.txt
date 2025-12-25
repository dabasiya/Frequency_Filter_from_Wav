cmake_minimum_required(VERSION 3.5)


project(Frequency_Filter)

add_subdirectory(WAV)
add_subdirectory(FFT)
add_executable(Frequency_Filter main.cpp)
target_link_libraries(Frequency_Filter PUBLIC WAV)
target_link_libraries(Frequency_Filter PUBLIC FFT)
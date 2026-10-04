cmake_minimum_required(VERSION 3.26)
project(SwRasterizerV1)

set(CMAKE_CXX_STANDARD 17)

add_executable(SwRasterizerV1 WIN32 main.cpp)
target_compile_definitions(SwRasterizerV1 PRIVATE _UNICODE UNICODE)
target_compile_options(SwRasterizerV1 PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/WX /W4 /EHsc>)
target_link_options(SwRasterizerV1 PRIVATE -municode)

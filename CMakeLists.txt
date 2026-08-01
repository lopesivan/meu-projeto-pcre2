cmake_minimum_required(VERSION 3.15)
project(pcre2-regex-example C)

find_package(PCRE2 REQUIRED)

add_executable(regex_example src/regex_example.c)
target_link_libraries(regex_example PRIVATE PCRE2::8BIT)

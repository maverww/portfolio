cmake_minimum_required(VERSION 3.21)
project(ClassicTests LANGUAGES CXX)
include(FetchContent)
FetchContent_Declare(matjson
    GIT_REPOSITORY https://github.com/geode-sdk/json.git
    GIT_TAG 72844b6196202caf4e7aab0dc2868cfb10d9b981 # v4.1.0, as in Geode 6.1
)
FetchContent_MakeAvailable(matjson)
add_executable(classic-tests main.cpp ../src/Classic.cpp)
target_compile_features(classic-tests PRIVATE cxx_std_23)
target_link_libraries(classic-tests PRIVATE mat-json)
enable_testing()
add_test(NAME classic COMMAND classic-tests)

add_executable(tab-tests tabs.cpp ../src/Classic.cpp)
target_compile_features(tab-tests PRIVATE cxx_std_23)
target_link_libraries(tab-tests PRIVATE mat-json)
add_test(NAME tabs COMMAND tab-tests)

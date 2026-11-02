include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

include(GoogleTest)
enable_testing()

add_executable(core_tests
    core/TestSquare.cpp
    core/TestEnPassant.cpp
)
target_link_libraries(core_tests GTest::gtest_main chess_core)
target_include_directories(core_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/modules/core/include
)
gtest_discover_tests(core_tests)

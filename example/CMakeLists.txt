add_executable(DequeTest
  Deque.cpp
  DequeDefaultTest.cpp
  DequeTest.cpp
  main.cpp
)
target_link_libraries(DequeTest PRIVATE CppUnitLite::CppUnitLite)

if(BUILD_TESTING)
  add_test(NAME DequeTest COMMAND DequeTest)
endif()

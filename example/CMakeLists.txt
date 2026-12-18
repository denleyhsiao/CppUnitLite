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

if(CPPUNITLITE_BUILD_LIGHT)
  add_executable(DequeLightTest
    Deque.cpp
    DequeLightTest.cpp
  )
  target_link_libraries(DequeLightTest PRIVATE CppUnitLite::Light)

  if(BUILD_TESTING)
    add_test(NAME DequeLightTest COMMAND DequeLightTest)
  endif()
endif()

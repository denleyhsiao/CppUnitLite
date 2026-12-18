add_executable(CppUnitLiteLightTest
  AssertionsTest.cpp
  main.cpp
)
target_link_libraries(CppUnitLiteLightTest PRIVATE CppUnitLite::Light)

add_executable(CppUnitLiteLightFailureTest
  FailureBehaviorTest.cpp
)
target_link_libraries(CppUnitLiteLightFailureTest PRIVATE CppUnitLite::Light)

add_test(NAME CppUnitLiteLightTest COMMAND CppUnitLiteLightTest)
add_test(NAME CppUnitLiteLightFailureTest COMMAND CppUnitLiteLightFailureTest)

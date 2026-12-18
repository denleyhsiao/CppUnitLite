add_executable(CppUnitLiteTest
  SimpleStringTest.cpp
  AssertionsTest.cpp
  main.cpp
)
target_link_libraries(CppUnitLiteTest PRIVATE CppUnitLite::CppUnitLite)

add_executable(CppUnitLiteFailureTest
  FailureBehaviorTest.cpp
)
target_link_libraries(CppUnitLiteFailureTest PRIVATE CppUnitLite::CppUnitLite)

add_test(NAME CppUnitLiteTest COMMAND CppUnitLiteTest)
add_test(NAME CppUnitLiteTestVerbose COMMAND CppUnitLiteTest -v)
add_test(NAME CppUnitLiteTestRepeat COMMAND CppUnitLiteTest -r 2)
add_test(NAME CppUnitLiteTestNegativeRepeat COMMAND CppUnitLiteTest -r -1)
add_test(NAME CppUnitLiteTestFilter COMMAND CppUnitLiteTest SimpleString)
add_test(NAME CppUnitLiteFailureTest COMMAND CppUnitLiteFailureTest)

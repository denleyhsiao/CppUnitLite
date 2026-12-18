
#ifndef TEST_H
#define TEST_H


// Test is a base class for all tests.  It provides a command interface for
// running tests (run) as well as a data member for recording the name of 
// the test.
//
// Tests are constructed using the TEST macro.  TEST creates a subclass of
// Test and static instance of that subclass.  If you look at the constructor
// for the Test class, you'll notice that it registers the created object 
// with a global TestRegistry.  These features combine to make test creation
// particularly easy.


#include <cmath>
#include <sstream>
#include <string>

class TestResult;


class Test
{
public:
	Test (const std::string& testName);
	virtual ~Test () {}

	virtual void	run (TestResult& result);
	virtual void	runTest (TestResult& result) = 0;

protected:
	std::string		name;

};



#define TEST(name,classUnderTest)\
	class classUnderTest##name##Test : public Test\
	{ \
		public: \
			classUnderTest##name##Test () : Test (#name "Test") {} \
			void runTest (TestResult& result_); \
	} classUnderTest##name##Instance; \
	void classUnderTest##name##Test::runTest (TestResult& result_)



// Here is a collection of testing macros that can be used in the 
// bodies of tests.  CHECK tests a boolean expression and records
// a failure if the expression evaluates to false.  CHECK_LONGS_EQUAL
// and CHECK_DOUBLES_EQUAL compare longs and doubles respectively.
//
// To make this an industrial strength test harness, you should
// add equals macros for various low level types as you develop them.
// If, for instance, you have a daterange class, the ability to compare
// them directly and print out their values in the test output is 
// invaluable.




#define CHECK(condition) \
do { \
	if (!(condition)) \
		result_.addFailure (Failure (#condition, name, __FILE__, __LINE__)); \
} while (0)

#define CHECK_LONGS_EQUAL(expected,actual)\
do {\
	long expectedTemp = (expected);\
	long actualTemp = (actual);\
	if (expectedTemp != actualTemp) {\
		std::ostringstream message;\
		message << "expected " << expectedTemp << " but was: " << actualTemp;\
		result_.addFailure (Failure (message.str (), name, __FILE__, __LINE__));\
	}\
} while (0)


#define CHECK_DOUBLES_EQUAL(expected,actual)\
do {\
	double expectedTemp = (expected);\
	double actualTemp = (actual);\
	if (std::fabs (expectedTemp - actualTemp) > 0.001) {\
		std::ostringstream message;\
		message << "expected " << expectedTemp << " but was: " << actualTemp;\
		result_.addFailure (Failure (message.str (), name, __FILE__, __LINE__));\
	}\
} while (0)



#endif




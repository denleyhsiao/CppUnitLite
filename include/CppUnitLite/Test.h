//
// Copyright (c) 2004 Michael Feathers and James Grenning
// Released under the terms of the GNU General Public License version 2 or later.
//

///////////////////////////////////////////////////////////////////////////////
//
// TEST.H
//
// This file contains the Test class along with the macros which make effective
// in the harness.
//
///////////////////////////////////////////////////////////////////////////////

#ifndef TEST_H
#define TEST_H


#include "CppUnitLite/SimpleString.h"
#include <math.h>
#include <string.h>

class TestResult;



class Test
{
public:

	Test (const SimpleString& groupName,
		const SimpleString& testName,
		const SimpleString& fileName,
		int lineNumber,
		void (*setUp)(),
		void (*tearDown)());
	virtual ~Test() {}

	virtual void	run (TestResult& result) = 0;
	virtual SimpleString getFormattedName() const;

	void setNext(Test *test);
	Test *getNext () const;
	const SimpleString& getName() const;
	const SimpleString& getFile() const;
	int getLineNumber() const;
	void setUp();
	void tearDown();

protected:

	virtual SimpleString getMacroName() const {return "TEST";}

private:

	SimpleString group_;
	SimpleString name_;
	SimpleString file_;
	int	lineNumber_;
	Test *next_;
	void (*setUp_)();
	void (*tearDown_)();

};

class IgnoredTest : public Test
{
public:
	IgnoredTest(const SimpleString& groupName,
		const SimpleString& testName,
		const SimpleString& fileName,
		int lineNumber);

	virtual void	run (TestResult& result);

protected:
	virtual SimpleString getMacroName() const {return "IGNORE_TEST";}

};



#define TEST(testGroup, testName)\
	class testGroup##testName##Test : public Test \
{ public: testGroup##testName##Test () : Test (#testGroup, #testName, __FILE__,__LINE__, &SetUp, &TearDown) {} \
	void run (TestResult& result_); } \
    testGroup##testName##Instance; \
void testGroup##testName##Test::run (TestResult& result_)

#define IGNORE_TEST(testGroup, testName)\
	class testGroup##testName##Test : public IgnoredTest \
{ public: testGroup##testName##Test () : IgnoredTest (#testGroup, #testName, __FILE__,__LINE__) {} \
	void thisNeverRuns (TestResult& result_); } \
    testGroup##testName##Instance; \
void testGroup##testName##Test::thisNeverRuns (TestResult& result_)

#define EXPORT_TEST_GROUP(testGroup)\
int externTestGroup##testGroup = 0;

#define IMPORT_TEST_GROUP(testGroup) \
	extern int externTestGroup##testGroup;\
int* p##testGroup = &externTestGroup##testGroup;

bool CppUnitLiteStrCmpEqual(Test* test, TestResult& result,
                            const char* expected, const char* actual,
                            long lineNumber);

//Check any boolean condition
#define CHECK(condition)\
do { result_.countCheck(); \
	if (!(condition)) \
	{ result_.addFailure (Failure (this, #condition, __LINE__)); return; } \
} while (0)


//This check needs the equality operator, and a StringFrom(YourType) function
#if __cplusplus >= 201103L
#define CHECK_EQUAL(expected,actual)\
do { result_.countCheck(); \
	const auto& expectedTemp = (expected); \
	const auto& actualTemp = (actual); \
	if (!(expectedTemp == actualTemp)) \
	{ result_.addFailure(EqualsFailure(this, StringFrom(expectedTemp), StringFrom(actualTemp), __LINE__)); \
	return; } \
} while (0)
#else
#define CHECK_EQUAL(expected,actual)\
do { result_.countCheck(); \
	if ((expected) == (actual)) ;\
	else { result_.addFailure(EqualsFailure(this, StringFrom(expected), StringFrom(actual), __LINE__)); \
	return; } \
} while (0)
#endif

//This check checks for char* string equality using strcmp.
//This makes up for the fact that CHECK_EQUAL only compares the pointers to char*'s
#define STRCMP_EQUAL(expected,actual)\
do { if (!CppUnitLiteStrCmpEqual(this, result_, (expected), (actual), __LINE__)) return; } while (0)


//Check two long integers for equality
#define LONGS_EQUAL(expected,actual)\
do { result_.countCheck(); \
	long actualTemp = (actual); \
	long expectedTemp = (expected); \
	if ((expectedTemp) != (actualTemp)) \
	{ result_.addFailure (EqualsFailure(this, StringFrom(expectedTemp), \
	StringFrom(actualTemp), __LINE__)); return; } \
} while (0)


//Check two doubles for equality within a tolerance threshold
#define DOUBLES_EQUAL(expected,actual,threshold)\
do { result_.countCheck(); \
	double actualTemp = (actual); \
	double expectedTemp = (expected); \
	if (fabs ((expectedTemp)-(actualTemp)) > (threshold)) \
	{ result_.addFailure (EqualsFailure(this, \
	StringFrom((double)expectedTemp), StringFrom((double)actualTemp), __LINE__)); return; } \
} while (0)


//Fail if you get to this macro
#define FAIL(text) \
do { result_.addFailure (Failure (this, (text), __LINE__)); return; } while (0)

#endif

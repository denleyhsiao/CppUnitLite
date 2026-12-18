//
// Copyright (c) 2004 Michael Feathers and James Grenning
// Released under the terms of the GNU General Public License version 2 or later.
//


#include "CppUnitLite/Test.h"
#include "CppUnitLite/TestRegistry.h"
#include "CppUnitLite/TestResult.h"
#include "CppUnitLite/Failure.h"
#include "CppUnitLite/EqualsFailure.h"
#include <stdio.h>

namespace
{
	void doNothing() {}
}


Test::Test (const SimpleString& groupName,
            const SimpleString& testName,
            const SimpleString& fileName,
            int lineNumber,
            void (*setUp)(),
            void (*tearDown)())
			: group_(groupName)
			, name_(testName)
			, file_(fileName)
			, lineNumber_(lineNumber)
			, next_(0)
			, setUp_(setUp)
			, tearDown_(tearDown)
{
	TestRegistry::addTest (this);
}

IgnoredTest::IgnoredTest(
						 const SimpleString& groupName,
						 const SimpleString& testName,
						 const SimpleString& fileName,
						 int lineNumber)
						 : Test(groupName, testName, fileName, lineNumber, doNothing, doNothing)
{
}

void IgnoredTest::run(TestResult& result)
{
	result.countIgnored();
}


Test *Test::getNext() const
{
	return next_;
}


void Test::setNext(Test *test)
{
	next_ = test;
}

const SimpleString& Test::getName() const
{

	return name_;
}

SimpleString Test::getFormattedName() const
{
    const char* format = "%s(%s, %s)";
    SimpleString macroName = getMacroName();
    size_t stageSize = strlen(format) - (3 * strlen("%s"))
        + macroName.size()
		+ group_.size ()
		+ name_.size ()
		+ 1;
    char *stage = new char [stageSize];

	snprintf(stage, stageSize, format,
		macroName.asCharString(),
		      group_.asCharString(),
			  name_.asCharString());

	SimpleString formattedName(stage);

    delete[] stage;
	return formattedName;
}

const SimpleString& Test::getFile() const
{
	return file_;
}


int Test::getLineNumber() const
{
    return lineNumber_;
}

void Test::setUp()
{
	(*setUp_)();
}

void Test::tearDown()
{
	(*tearDown_)();
}

bool CppUnitLiteStrCmpEqual(Test* test, TestResult& result,
                            const char* expected, const char* actual,
                            long lineNumber)
{
	result.countCheck();
	if (expected == NULL || actual == NULL)
	{
		if (expected != actual)
		{
			result.addFailure(EqualsFailure(test,
				expected ? StringFrom(expected) : SimpleString("(null)"),
				actual ? StringFrom(actual) : SimpleString("(null)"),
				lineNumber));
			return false;
		}
		return true;
	}
	if (strcmp(expected, actual) != 0)
	{
		result.addFailure(EqualsFailure(test, StringFrom(expected), StringFrom(actual), lineNumber));
		return false;
	}
	return true;
}

//
// Copyright (c) 2004 Michael Feathers and James Grenning
// Released under the terms of the GNU General Public License version 2 or later.
//


#include "CppUnitLiteConfig.h"
#include "CppUnitLite/Test.h"
#include "CppUnitLite/TestResult.h"
#include "CppUnitLite/TestRegistry.h"
#include "CppUnitLite/Failure.h"
#ifdef ENABLE_MEMORYLEAKWARN
#include "CppUnitLite/MemoryLeakWarning.h"
#endif
#include <stdio.h>

TestRegistry::TestRegistry()
: tests(0)
, verbose_(false)
, filter_("")
, dotCount(0)
{
}

void TestRegistry::addTest (Test *test)
{
	instance ().add (test);
}


void TestRegistry::runAllTests (TestResult& result)
{
	instance ().run (result);
}

TestRegistry& TestRegistry::instance ()
{
	static TestRegistry registry;
	return registry;
}


void TestRegistry::add (Test *test)
{
	test->setNext (tests);
	tests = test;
}


void TestRegistry::run (TestResult& result)
{
	dotCount = 0;
	result.testsStarted ();

	for (Test *test = tests; test != 0; test = test->getNext ())
	{
		result.countTest();
		if (testShouldRun(test, result) )
		{
			print(test);
#ifdef ENABLE_MEMORYLEAKWARN
			MemoryLeakWarning::CheckPointUsage();
#endif
			test->setUp();
			test->run(result);
			result.countRun();
			test->tearDown();

#ifdef ENABLE_MEMORYLEAKWARN
			if (MemoryLeakWarning::UsageIsNotBallanced())
			{
				result.addFailure(Failure(test, MemoryLeakWarning::Message()));
			}
#endif
		}
	}

	result.testsEnded ();
}

void TestRegistry::verbose()
{
    instance().verbose_ = 1;
}

void TestRegistry::filter(SimpleString& f)
{
    instance().filter_ = f;
}

bool TestRegistry::testShouldRun(Test* test, TestResult& result)
{

    if (test->getName().contains(filter_) )
		return true;
    else
    {
		result.countFilteredOut();
		return false;;
    }

}


void TestRegistry::print(Test* test)
{
	if (verbose_)
		printf("%s\n", test->getFormattedName().asCharString());
	else
	{
		printf(".");
		if (++dotCount % 50 == 0)
			printf("\n");
	}

}

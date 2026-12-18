#include "CppUnitLite/CppUnitLite.h"
#include "CppUnitLite/TestDefaultConfig.h"
#include <stdio.h>

TEST(FailureBehavior, CheckFails)
{
	CHECK(1 == 2);
}

TEST(FailureBehavior, CheckEqualFails)
{
	CHECK_EQUAL(1, 2);
}

TEST(FailureBehavior, StrcmpEqualFails)
{
	STRCMP_EQUAL("expected", "actual");
}

TEST(FailureBehavior, StrcmpEqualNullFails)
{
	STRCMP_EQUAL("expected", static_cast<const char*>(NULL));
}

TEST(FailureBehavior, LongsEqualFails)
{
	LONGS_EQUAL(10L, 20L);
}

TEST(FailureBehavior, DoublesEqualFails)
{
	DOUBLES_EQUAL(1.0, 2.0, 0.1);
}

TEST(FailureBehavior, ExplicitFail)
{
	FAIL("intentional failure");
}

IGNORE_TEST(FailureBehavior, IgnoredDoesNotCountAsFailure)
{
	FAIL("should not run");
}

int main(int argc, char* argv[])
{
	const int expectedFailures = 7;
	int failures = CommandLineTestRunner::RunAllTests(argc, argv);
	if (failures != expectedFailures)
	{
		fprintf(stderr, "Expected %d failures, got %d\n", expectedFailures, failures);
		return 1;
	}
	return 0;
}

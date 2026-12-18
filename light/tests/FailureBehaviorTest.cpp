#include "CppUnitLite/CppUnitLite.h"
#include <cfloat>
#include <iostream>

TEST(CheckFails, FailureBehavior)
{
	CHECK(1 == 2);
}

TEST(CheckLongsEqualFails, FailureBehavior)
{
	CHECK_LONGS_EQUAL(10L, 20L);
}

TEST(CheckDoublesEqualFails, FailureBehavior)
{
	CHECK_DOUBLES_EQUAL(1.0, 2.0);
}

TEST(CheckDoublesLargeValueFails, FailureBehavior)
{
	CHECK_DOUBLES_EQUAL(DBL_MAX, 0.0);
}

int main()
{
	TestResult tr;
	TestRegistry::runAllTests(tr);
	if (tr.getTestCount() != 4 || tr.getFailureCount() != 4)
	{
		std::cerr << "Expected 4 tests / 4 failures, got "
		          << tr.getTestCount() << " tests / "
		          << tr.getFailureCount() << " failures" << std::endl;
		return 1;
	}
	return 0;
}

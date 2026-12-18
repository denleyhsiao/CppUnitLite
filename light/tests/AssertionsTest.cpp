#include "CppUnitLite/CppUnitLite.h"
#include <cfloat>
#include <climits>
#include <sstream>

namespace
{
	int evalCount = 0;

	long countLong(long value)
	{
		evalCount++;
		return value;
	}

	double countDouble(double value)
	{
		evalCount++;
		return value;
	}
}

TEST(BasicMacros, Assertions)
{
	CHECK(true);
	CHECK_LONGS_EQUAL(42L, 42L);
	CHECK_LONGS_EQUAL(LONG_MIN, LONG_MIN);
	CHECK_LONGS_EQUAL(LONG_MAX, LONG_MAX);
	CHECK_DOUBLES_EQUAL(3.14159, 3.14160);
	CHECK_DOUBLES_EQUAL(DBL_MAX, DBL_MAX);
}

TEST(SingleEvaluation, Assertions)
{
	evalCount = 0;
	CHECK_LONGS_EQUAL(countLong(10L), countLong(10L));
	CHECK_LONGS_EQUAL(2, evalCount);

	evalCount = 0;
	CHECK_DOUBLES_EQUAL(countDouble(1.5), countDouble(1.5));
	CHECK_LONGS_EQUAL(2, evalCount);
}

TEST(MacroControlFlow, Assertions)
{
	bool flag = true;
	if (flag)
		CHECK(1 + 1 == 2);
	else
		CHECK(false);

	if (!flag)
		CHECK(false);
	else
		CHECK_LONGS_EQUAL(2L, 1L + 1L);
}

TEST(FailureFormatting, Assertions)
{
	Failure f("x == 1", "SampleTest", "sample.cpp", 42);
	std::ostringstream oss;
	oss << f;
	std::string out = oss.str();
	CHECK(out.find("x == 1") != std::string::npos);
	CHECK(out.find("42") != std::string::npos);
	CHECK(out.find("sample.cpp") != std::string::npos);
}

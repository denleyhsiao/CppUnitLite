#include "CppUnitLite/CppUnitLite.h"
#include "CppUnitLite/TestDefaultConfig.h"

#if __cplusplus >= 201103L
namespace
{
	int evalCount = 0;

	int incrementAndReturn(int value)
	{
		evalCount++;
		return value;
	}
}
#endif

TEST(Assertions, BasicMacros)
{
	CHECK(true);
	CHECK_EQUAL(42, 42);
	CHECK_EQUAL(100L, 100L);
	CHECK_EQUAL(true, true);
	CHECK_EQUAL(SimpleString("ok"), SimpleString("ok"));
	STRCMP_EQUAL("hello", "hello");
	STRCMP_EQUAL(static_cast<const char*>(NULL), static_cast<const char*>(NULL));
	LONGS_EQUAL(12345L, 12345L);
	DOUBLES_EQUAL(3.14159, 3.14160, 0.001);
}

TEST(Assertions, MacroControlFlowSafety)
{
	bool flag = true;
	if (flag)
		CHECK(1 + 1 == 2);
	else
		FAIL("unreachable");

	if (!flag)
		FAIL("unreachable");
	else
		LONGS_EQUAL(2, 1 + 1);
}

#if __cplusplus >= 201103L
TEST(Assertions, CheckEqualEvaluatesOnce)
{
	evalCount = 0;
	CHECK_EQUAL(incrementAndReturn(7), incrementAndReturn(7));
	LONGS_EQUAL(2, evalCount);
}
#endif

TEST(Assertions, DeleteNullptrAndBalancedAllocations)
{
	int* nullPtr = NULL;
	int* nullArray = NULL;
	delete nullPtr;
	delete[] nullArray;

	int* single = new int(10);
	int* array = new int[4];
	array[0] = *single;
	LONGS_EQUAL(10, array[0]);
	delete single;
	delete[] array;
}

IGNORE_TEST(Assertions, IgnoredTestDoesNotRun)
{
	FAIL("ignored test must never execute");
}

#include "CppUnitLite/CppUnitLite.h"
#include "Deque.h"

TEST(Construction, DequeLight)
{
	Deque d;
	CHECK_LONGS_EQUAL(0, d.size());
}

TEST(PushAndPop, DequeLight)
{
	Deque d;
	d.push_front(0);
	d.push_back(1);
	d.push_back(2);
	CHECK_LONGS_EQUAL(3, d.size());
	CHECK_LONGS_EQUAL(0, d.pop_front());
	CHECK_LONGS_EQUAL(2, d.pop_back());
	CHECK_LONGS_EQUAL(1, d.size());
}

TEST(CopyAndSelfAssign, DequeLight)
{
	Deque d;
	d.push_front(42);
	Deque d2 = d;
	Deque& self = d;
	d = self;
	CHECK_LONGS_EQUAL(42, d.pop_front());
	CHECK_LONGS_EQUAL(42, d2.pop_front());
}

int main()
{
	TestResult tr;
	TestRegistry::runAllTests(tr);
	return tr.getFailureCount() == 0 ? 0 : 1;
}

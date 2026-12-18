#include "CppUnitLite/CppUnitLite.h"

int main()
{
	TestResult tr;
	TestRegistry::runAllTests(tr);
	return tr.getFailureCount() == 0 ? 0 : 1;
}

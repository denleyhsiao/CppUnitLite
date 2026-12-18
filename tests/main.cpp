#include "CppUnitLite/CppUnitLite.h"

int main(int argc, char* argv[])
{
	return CommandLineTestRunner::RunAllTests(argc, argv) == 0 ? 0 : 1;
}

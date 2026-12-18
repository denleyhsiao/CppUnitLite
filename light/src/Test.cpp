

#include "CppUnitLite/Test.h"
#include "CppUnitLite/TestRegistry.h"
#include "CppUnitLite/TestResult.h"



Test::Test (const std::string& testName) : name (testName) 
{
	TestRegistry::addTest (this);
}


void Test::run (TestResult& result) 
{
	runTest (result);
	result.testWasRun();
}


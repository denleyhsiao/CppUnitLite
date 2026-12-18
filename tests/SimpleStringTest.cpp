#include "CppUnitLite/CppUnitLite.h"
#include "CppUnitLite/TestDefaultConfig.h"
#include <float.h>
#include <limits.h>

TEST(SimpleString, DefaultConstruct)
{
	SimpleString s;
	LONGS_EQUAL(0, s.size());
	STRCMP_EQUAL("", s.asCharString());
}

TEST(SimpleString, ConstructFromCStringAndNull)
{
	SimpleString s("hello");
	LONGS_EQUAL(5, s.size());
	STRCMP_EQUAL("hello", s.asCharString());

	SimpleString empty(NULL);
	LONGS_EQUAL(0, empty.size());
	STRCMP_EQUAL("", empty.asCharString());
}

TEST(SimpleString, CopyAndAssign)
{
	SimpleString a("alpha");
	SimpleString b(a);
	CHECK_EQUAL(a, b);

	SimpleString c("gamma");
	c = a;
	CHECK_EQUAL(a, c);

	SimpleString& self = c;
	c = self;
	STRCMP_EQUAL("alpha", c.asCharString());
}

TEST(SimpleString, ContainsAndEquality)
{
	SimpleString haystack("CppUnitLite framework");
	CHECK(haystack.contains("Unit"));
	CHECK(haystack.contains(""));
	CHECK(!haystack.contains("Missing"));
	CHECK(SimpleString("abc") == SimpleString("abc"));
	CHECK(!(SimpleString("abc") == SimpleString("def")));
}

TEST(SimpleString, StringFromTypes)
{
	STRCMP_EQUAL("true", StringFrom(true).asCharString());
	STRCMP_EQUAL("false", StringFrom(false).asCharString());
	STRCMP_EQUAL("text", StringFrom("text").asCharString());
	STRCMP_EQUAL("", StringFrom(static_cast<const char*>(NULL)).asCharString());
	STRCMP_EQUAL("-42", StringFrom(-42).asCharString());
	STRCMP_EQUAL("123456", StringFrom(123456L).asCharString());
	CHECK(StringFrom(LONG_MIN).size() > 0);
	CHECK(StringFrom(LONG_MAX).size() > 0);
	CHECK(StringFrom(3.14).contains("3.14"));
	CHECK(StringFrom(DBL_MAX).size() > 300);
	STRCMP_EQUAL("copy", StringFrom(SimpleString("copy")).asCharString());
}

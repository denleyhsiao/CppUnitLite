//
// Copyright (c) 2004 Michael Feathers and James Grenning
// Released under the terms of the GNU General Public License version 2 or later.
//



#include "CppUnitLite/EqualsFailure.h"

#include <cstdio>  // for sprintf()
#include <cstring> // for strlen()

EqualsFailure::EqualsFailure(Test* test,
                        const SimpleString& expected,
                        const SimpleString& actual,
                        long theLineNumber)
: Failure(test, theLineNumber)
{
	const char *format = "\texpected <%s>\n\tbut was  <%s>";
	size_t stageSize = strlen(format) - (2 * strlen("%s"))
					+ expected.size ()
					+ actual.size ()
					+ 1;

	char *stage = new char [stageSize];

	snprintf(stage, stageSize, format,
		expected.asCharString(),
		actual.asCharString());

	setMessage(stage);
	delete[] stage;
}

void EqualsFailure::printSpecifics()const
{
    fprintf (stdout, "%s",
		getMessage());
}

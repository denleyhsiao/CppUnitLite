//
// Copyright (c) 2004 Michael Feathers and James Grenning
// Released under the terms of the GNU General Public License version 2 or later.
//



#include "CppUnitLite/Failure.h"
#include "CppUnitLite/Test.h"

#include <cstdio>

Failure::Failure(Test* test, const SimpleString& theMessage, long theLineNumber)
: message (theMessage)
, testName (test->getFormattedName())
, fileName (test->getFile())
, lineNumber (theLineNumber >= 0 ? theLineNumber : test->getLineNumber())
{
}

Failure::Failure(Test* test, long theLineNumber)
: message("no message")
, testName (test->getFormattedName())
, fileName (test->getFile())
, lineNumber (theLineNumber >= 0 ? theLineNumber : test->getLineNumber())
{
}

Failure::Failure( const Failure& other)
: message (other.message)
, testName (other.testName)
, fileName (other.fileName)
, lineNumber (other.lineNumber)
{
}

void Failure::setMessage( const char* value )
{
	message = value;
}

const char* Failure::getMessage() const
{
	return message.asCharString();
}

void Failure::printLeader()const
{
    fprintf (stdout, "\nFailure in %s\n\t%s\n\tline: %ld\n",
        testName.asCharString(),
        fileName.asCharString(),
        lineNumber);
}

void Failure::print()const
{
    printLeader();
    printSpecifics();
    printTrailer();
}

void Failure::printSpecifics()const
{
    fprintf (stdout, "\t%s",
		message.asCharString());
}

void Failure::printTrailer()const
{
    fprintf (stdout, "\n\n");
}

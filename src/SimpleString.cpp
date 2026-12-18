//
// Copyright (c) 2004 Michael Feathers and James Grenning
// Released under the terms of the GNU General Public License version 2 or later.
//


#include "CppUnitLite/SimpleString.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

static const int DEFAULT_SIZE = 64;

SimpleString::SimpleString ()
: buffer(new char [1])
{
	buffer [0] = '\0';
}


SimpleString::SimpleString (const char *otherBuffer)
{
	if (otherBuffer == NULL)
	{
		buffer = new char [1];
		buffer [0] = '\0';
	}
	else
	{
		buffer = new char [strlen (otherBuffer) + 1];
		strcpy (buffer, otherBuffer);
	}
}

SimpleString::SimpleString (const SimpleString& other)
{
	buffer = new char [other.size() + 1];
	strcpy(buffer, other.buffer);
}


SimpleString& SimpleString::operator= (const SimpleString& other)
{
	if (this != &other)
	{
		char *newBuffer = new char [other.size() + 1];
		strcpy(newBuffer, other.buffer);
		delete[] buffer;
		buffer = newBuffer;
	}
	return *this;
}

bool SimpleString::contains(const SimpleString& other) const
{
    return strstr(buffer, other.buffer) != NULL;
}

char *SimpleString::asCharString () const
{
	return buffer;
}

int SimpleString::size() const
{
	return static_cast<int>(strlen (buffer));
}

SimpleString::~SimpleString ()
{
	delete [] buffer;
}


bool operator== (const SimpleString& left, const SimpleString& right)
{
  return 0 == strcmp (left.asCharString (), right.asCharString ());
}


SimpleString StringFrom (bool value)
{
	return SimpleString(value ? "true" : "false");
}

SimpleString StringFrom (const char *value)
{
	return SimpleString(value);
}

SimpleString StringFrom (int value)
{
	return StringFrom(static_cast<long>(value));
}

SimpleString StringFrom (long value)
{
	char buffer [DEFAULT_SIZE];
	snprintf (buffer, sizeof (buffer), "%ld", value);

	return SimpleString(buffer);
}

SimpleString StringFrom (double value)
{
	char buffer [DEFAULT_SIZE];
	int needed = snprintf (buffer, sizeof (buffer), "%lf", value);
	if (needed < 0)
	{
		return SimpleString("");
	}
	if (static_cast<size_t>(needed) >= sizeof (buffer))
	{
		char *largeBuffer = new char [needed + 1];
		snprintf (largeBuffer, static_cast<size_t>(needed) + 1, "%lf", value);
		SimpleString result(largeBuffer);
		delete[] largeBuffer;
		return result;
	}

	return SimpleString(buffer);
}

SimpleString StringFrom (const SimpleString& value)
{
	return SimpleString(value);
}

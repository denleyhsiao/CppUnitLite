#include "CppUnitLite/MemoryLeakWarning.h"

#include <new>
#include <stdlib.h>
#include <stdio.h>

#if __cplusplus >= 201103L
#define CPPUNITLITE_NOEXCEPT noexcept
#define CPPUNITLITE_THROW_BAD_ALLOC
#else
#define CPPUNITLITE_NOEXCEPT throw()
#define CPPUNITLITE_THROW_BAD_ALLOC throw(std::bad_alloc)
#endif

static int allocatedBlocks = 0;
static int initialBlocksUsed = 0;
static int allocatedArrays = 0;
static int initialArraysUsed = 0;

static char message[100] = "";

void  FinalReport()
{

	if (initialBlocksUsed != allocatedBlocks || initialArraysUsed != allocatedArrays )
    {
		printf("initial blocks=%d, allocated blocks=%d\ninitial arrays=%d, allocated arrays=%d\n",
			initialBlocksUsed, allocatedBlocks, initialArraysUsed, allocatedArrays);

		printf("Memory new/delete imbalance after running tests\n");
    }
}

static int blockUsageCheckPoint = 0;
static int arrayUsageCheckPoint = 0;
static int ignoreCount = 0;
static bool atexitRegistered = false;

void MemoryLeakWarning::Enable()
{
  initialBlocksUsed = allocatedBlocks;
  initialArraysUsed = allocatedArrays;
  if (!atexitRegistered)
  {
    atexit(FinalReport);
    atexitRegistered = true;
  }
}

void MemoryLeakWarning::Report()
{
  int blockBalance = allocatedBlocks - initialBlocksUsed;
  int arrayBalance = allocatedArrays - initialArraysUsed;
  if (blockBalance == 0 && arrayBalance == 0)
    ;
  else if (blockBalance + arrayBalance == 0)
    printf("No leaks but some arrays were deleted without []\n");
  else
    {
      if (blockBalance > 0)
        printf("Memory leak! %d blocks not deleted\n", blockBalance);
      if (arrayBalance > 0)
        printf("Memory leak! %d arrays not deleted\n", arrayBalance);
      if (blockBalance < 0)
        printf("More blocks deleted than newed! %d extra deletes\n", blockBalance);
      if (arrayBalance < 0)
        printf("More arrays deleted than newed! %d extra deletes\n", arrayBalance);

      printf("NOTE - some memory leaks appear to be allocated statics that are not released\n"
             "     - by the standard library\n"
             "     - Use the -r switch on your unit tests to repeat the test sequence\n"
             "     - If no leaks are reported on the second pass, it is likely a static\n"
             "     - that is not released\n");
    }
}

void MemoryLeakWarning::CheckPointUsage()
{
  blockUsageCheckPoint = allocatedBlocks;
  arrayUsageCheckPoint = allocatedArrays;
}

bool MemoryLeakWarning::UsageIsNotBallanced()
{
  int arrayBalance = allocatedArrays - arrayUsageCheckPoint;
  int blockBalance = allocatedBlocks - blockUsageCheckPoint;

  if (ignoreCount != 0 && blockBalance + arrayBalance == ignoreCount)
    return false;
  if (blockBalance == 0 && arrayBalance == 0)
    return false;
  else if (blockBalance + arrayBalance == 0)
    snprintf(message, sizeof(message), "No leaks but some arrays were deleted without []\n");
  else
    {
      int nchars = 0;
      message[0] = '\0';
      if (blockUsageCheckPoint != allocatedBlocks)
        nchars = snprintf(message, sizeof(message), "this test leaks %d blocks",
                          allocatedBlocks - blockUsageCheckPoint);

      if (arrayUsageCheckPoint != allocatedArrays)
        {
          if (nchars > 0 && static_cast<size_t>(nchars) < sizeof(message))
            snprintf(message + nchars, sizeof(message) - static_cast<size_t>(nchars),
                     "; this test leaks %d arrays",
                     allocatedArrays - arrayUsageCheckPoint);
          else if (nchars == 0)
            snprintf(message, sizeof(message), "this test leaks %d arrays",
                     allocatedArrays - arrayUsageCheckPoint);
        }
    }

  return true;
}

const char* MemoryLeakWarning::Message()
{
  return message;
}

void* operator new(size_t size) CPPUNITLITE_THROW_BAD_ALLOC
{
  if (size == 0)
    size = 1;
  void* mem = malloc(size);
  if (mem == NULL)
    throw std::bad_alloc();
  allocatedBlocks++;
  return mem;
}

void operator delete(void* mem) CPPUNITLITE_NOEXCEPT
{
  if (mem == NULL)
    return;
  allocatedBlocks--;
  free(mem);
}

void* operator new[](size_t size) CPPUNITLITE_THROW_BAD_ALLOC
{
  if (size == 0)
    size = 1;
  void* mem = malloc(size);
  if (mem == NULL)
    throw std::bad_alloc();
  allocatedArrays++;
  return mem;
}

void operator delete[](void* mem) CPPUNITLITE_NOEXCEPT
{
  if (mem == NULL)
    return;
  allocatedArrays--;
  free(mem);
}

#ifdef __cpp_sized_deallocation
void operator delete(void* mem, size_t) CPPUNITLITE_NOEXCEPT
{
  operator delete(mem);
}

void operator delete[](void* mem, size_t) CPPUNITLITE_NOEXCEPT
{
  operator delete[](mem);
}
#endif

void IgnoreLeaks(int n)
{
    ignoreCount = n;
}

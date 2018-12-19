#include "../inc/MemCheck.hpp"
#include "../inc/MemCheck_HashTable.hpp"

/* 
 * MemCheck.cpp
 *
 * (c) 2018 Julian Parkin
 *
 * MemCheck functions implementation
 */

/* Global address records */
static MemCheck::HashTable g_single;
static MemCheck::HashTable g_array;

/* Error messages */
#define MSG_DOUBLE_FREE "Tried to delete pointer already deleted\n"
#define MSG_INVALID     "Tried to delete invalid pointer\n"
#define MSG_ARRAY_FREE  "Tried to use delete[] on memory allocated with new\n"
#define MSG_SINGLE_FREE "Tried to use delete on memory allocated with new[]\n"

void *operator new(std::size_t sz)
{
  void *ret = std::malloc(sz);
  g_single.add(ret);
  return ret;
}

void *operator new[](std::size_t sz)
{
  void *ret = std::malloc(sz);
  g_array.add(ret);
  return ret;
}

void operator delete(void *ptr)
{
  if (ptr == NULL)
    return;
 
  switch (g_single.free(ptr)) {
  case MemCheck::AddressStatus_freed:
    EXIT(MSG_DOUBLE_FREE);
    break;
  case MemCheck::AddressStatus_invalid: 
    if (g_array.status(ptr) != MemCheck::AddressStatus_invalid)
      EXIT(MSG_SINGLE_FREE);
    EXIT(MSG_INVALID);
    break;
  case MemCheck::AddressStatus_ok:
    std::free(ptr);
    break;
  }
}

void operator delete[](void *ptr)
{
  if (ptr == NULL)
    return;

  switch (g_array.free(ptr)) {
  case MemCheck::AddressStatus_freed:
    EXIT(MSG_DOUBLE_FREE);
    break;
  case MemCheck::AddressStatus_invalid: 
    if (g_single.status(ptr) != MemCheck::AddressStatus_invalid)
      EXIT(MSG_ARRAY_FREE);
    EXIT(MSG_INVALID);
    break;
  case MemCheck::AddressStatus_ok:
    std::free(ptr);
    break;
  }
}

bool MemCheck::check_memleak()
{
  if (g_single.has_active_mem())
    return true;

  if (g_array.has_active_mem())
    return true;

  return false;
}

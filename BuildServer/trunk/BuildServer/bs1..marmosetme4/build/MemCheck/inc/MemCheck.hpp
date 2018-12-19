#ifndef MEMCHECK_H
#define MEMCHECK_H

#if __cplusplus < 201103L
#error "MemCheck requires C++11"
#endif

#include <cstdlib>

/* 
 * MemCheck.hpp
 *
 * (c) 2018 Julian Parkin
 *
 *
 * MemCheck public interface
 */

#define RETURN_CODE_MC_FAIL 127

#define EXIT(str)                               \
  do {                                          \
    std::printf(str);                           \
    std::exit(RETURN_CODE_MC_FAIL);             \
  } while(false)

void *operator new(std::size_t sz);
void *operator new[](std::size_t sz);

void operator delete(void *ptr);
void operator delete[](void *ptr);

namespace MemCheck {

  bool check_memleak();

}

#endif  /* MEMCHECK_H */

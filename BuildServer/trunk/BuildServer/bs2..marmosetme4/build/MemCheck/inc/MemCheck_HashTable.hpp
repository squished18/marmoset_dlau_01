#ifndef MC_HASHTABLE
#define MC_HASHTABLE

#include <cstdint>

#if UINTPTR_MAX > UINT64_MAX
#error "MemCheck only supports systems with a pointer width at most 8 bytes"
#endif

#include <cstdio>

/* 
 * MemCheck_HashTable.hpp
 *
 * (c) 2018 Julian Parkin
 *
 * Internal hash table declarations
 */

namespace MemCheck {

  enum AddressStatus {
    AddressStatus_ok,
    AddressStatus_freed,
    AddressStatus_invalid
  };

  struct Address {
    void *addr;
    bool  in_use;
  };

  class HashTable {

  public:
    HashTable();
    ~HashTable();

    void          add(void *addr);
    AddressStatus free(void *addr);

    bool          has_active_mem();
    AddressStatus status(void *addr);
  private:
    void expand();
    int lookup(void *addr);
    void update(void *addr, bool in_use);

    static int const INIT_TABLE_SZ = 32;

    Address *m_addrs;
    int      m_sz;
    int      m_used;

    int      m_live_allocs;
  };

}

#endif /* MC_HASHTABLE */

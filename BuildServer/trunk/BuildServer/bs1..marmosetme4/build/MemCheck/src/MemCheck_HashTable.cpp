#include "../inc/MemCheck_HashTable.hpp"

#include <cstdint>
#include <cstdlib>
#include <cstring>

/* 
 * MemCheck_HashTable.cpp
 *
 * (c) 2018 Julian Parkin
 *
 * MemCheck hash table implemenation for tracking allocations
 */

namespace MemCheck {

  static std::uint64_t hash(void *addr)
  {
    /* 
     * Austin Appleby's MurmurHash2, hardcoded to process a single
     * 64-bit input
     */
    std::uint64_t const a = 0xc6a4a7935bd1e995;
    std::uint64_t const b = 47;

    register std::uint64_t h = 8 * a;
    register std::uint64_t k = reinterpret_cast<uint64_t>(addr);
 
    k *= a;
    k ^= k >> b;
    k *= a;

    h ^= k;
    h *= a * a;

    h ^= h >> b;
    h *= a;
    h ^= h >> b;

    return h;
  }

  HashTable::HashTable()
    : m_sz          (INIT_TABLE_SZ)
    , m_used        (0)
    , m_live_allocs (0)
  {
    /* 
     * We don't want to call new here since we've overloaded it. Since
     * a struct Address is trivially constructable, this is ok to
     * do. Note that using calloc gives us reliable zero
     * intilialization.
     */
    m_addrs = static_cast<Address*>(std::calloc(m_sz, sizeof(*m_addrs)));
  }

  HashTable::~HashTable()
  {
    std::free(m_addrs);
    m_sz = -1;
  }

  void HashTable::add(void *addr)
  {
    ++m_live_allocs;
    update(addr, true);
  }

  AddressStatus HashTable::free(void *addr)
  {
    int idx = lookup(addr);

    if (m_addrs[idx].addr == NULL)
      return AddressStatus_invalid;
    
    if (m_addrs[idx].in_use == false)
      return AddressStatus_freed;

    --m_live_allocs;
    m_addrs[idx].in_use = false;

    return AddressStatus_ok;
  }

  bool HashTable::has_active_mem()
  {
    return (m_live_allocs != 0);
  }

  AddressStatus HashTable::status(void *addr)
  {
    int idx = lookup(addr);

    if (m_addrs[idx].addr == NULL)
      return AddressStatus_invalid;

    if (m_addrs[idx].in_use == false)
      return AddressStatus_freed;

    return AddressStatus_ok;
  }

  void HashTable::expand()
  {
    Address *old = m_addrs;
    m_sz *= 2; // double size every expansion
    m_addrs = static_cast<Address*>(std::calloc(m_sz, sizeof(*m_addrs)));

    for (int i = 0; i < m_sz / 2; ++i) {
      if (old[i].addr != 0)
        update(old[i].addr, old[i].in_use);
    }

    std::free(old);
  }

  int HashTable::lookup(void *addr)
  {
    int idx = hash(addr) % m_sz;

    while (m_addrs[idx].addr != NULL
           && m_addrs[idx].addr != addr)
      idx = (idx + 1) % m_sz;

    return idx;
  }

  void HashTable::update(void *addr, bool in_use)
  {
    int idx = HashTable::lookup(addr);

    bool should_expand = false;
    if (m_addrs[idx].addr == NULL) {
      ++m_used;
      m_addrs[idx].addr = addr;

      if (m_used * 10 / m_sz >= 8)
        should_expand = true;
    }

    m_addrs[idx].in_use = in_use;

    if (should_expand)
      expand();
  }

}

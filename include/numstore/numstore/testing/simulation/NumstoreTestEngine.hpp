#pragma once

#include "numstore/core/csx_assert.h"
#include "numstore/core/stdtypes.h"

#include <random>
#include <string>
#include <unordered_map>
#include <utility>

struct BeginOp
{};

struct CommitOp
{};

struct CreateOp
{};

class NumstoreVariable {
 private:
  uint64_t    len;
  std::string name;
  std::string type;
};

// Random key, excluding one particular key
template <typename K, typename V>
bool
randomKeyExcept (const std::unordered_map<K, V> &m, const K &excluded, std::mt19937 &gen, K &out)
{
  std::size_t count = m.size () - m.count (excluded);
  if (count == 0) {
    return false;
  }

  std::uniform_int_distribution<std::size_t> dist (0, count - 1);
  std::size_t                                target = dist (gen);

  for (const auto &kv : m) {
    if (kv.first == excluded) {
      continue;
    }
    if (target-- == 0) {
      out = kv.first;
      return true;
    }
  }
  return false; // not reached
}

class NumstoreMeta {
 public:
  u32
  nvars () const
  {
    return vars.size ();
  }

  const std::string &
  get_unique_name (std::mt19937 &gen) const
  {
    ASSERT (!vars.empty ());
    std::uniform_int_distribution<std::size_t> dist (0, vars.size () - 1);
    size_t                                     idx = dist (gen);
    return std::next (vars.begin (), idx)->first;
  }

  const std::string &
  get_unique_name_not (std::mt19937 &gen, const std::string &var) const
  {
    ASSERT (vars.size () >= 2);

    std::uniform_int_distribution<std::size_t> dist (0, vars.size () - 1);

    size_t                                     idx = dist (gen);
    for (const auto &kv : vars) {
      if (kv.first == var) {
        continue;
      }
      if (idx-- == 0) {
        return kv.first;
      }
    }

    UNREACHABLE ();
  }

  const NumstoreVariable
  get (std::string &name) const
  {
    return vars.at (name);
  }

  void add (std::string_view name, std::string_view type, uint64_t len);

 private:
  std::unordered_map<std::string, NumstoreVariable> vars;
};

class NumstoreTestEngine {};

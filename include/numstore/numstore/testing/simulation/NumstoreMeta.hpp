#pragma once

#include "numstore/core/stdtypes.h"

#include <random>
#include <string>
#include <unordered_map>

struct NumstoreVariable
{
  uint64_t    len;
  std::string name;
  std::string type;
};

class NumstoreMeta {
 public:
  u32
  nvars () const
  {
    return vars.size ();
  }

  const NumstoreVariable
  get (std::string &name) const
  {
    return vars.at (name);
  }

  void
  add (const std::string &name, const std::string &type, uint64_t len)
  {
    vars[name] = NumstoreVariable{len, name, type};
  }

  const std::string &get_unique_name (std::mt19937 &gen) const;
  const std::string &get_unique_name_not (std::mt19937 &gen, const std::string &var) const;

 private:
  std::unordered_map<std::string, NumstoreVariable> vars;
};

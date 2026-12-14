#include "numstore/numstore/testing/simulation/NumstoreMeta.hpp"

#include "numstore/core/csx_assert.h"

const std::string &
NumstoreMeta::get_unique_name (std::mt19937 &gen) const
{
  ASSERT (!vars.empty ());
  std::uniform_int_distribution<std::size_t> dist (0, vars.size () - 1);
  size_t                                     idx = dist (gen);
  return std::next (vars.begin (), idx)->first;
}

const std::string &
NumstoreMeta::get_unique_name_not (std::mt19937 &gen, const std::string &var) const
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

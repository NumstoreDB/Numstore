/// Copyright 2026 Theo Lincke
///
/// Licensed under the Apache License, Version 2.0 (the "License");
/// you may not use this file except in compliance with the License.
/// You may obtain a copy of the License at
///
///     http://www.apache.org/licenses/LICENSE-2.0
///
/// Unless required by applicable law or agreed to in writing, software
/// distributed under the License is distributed on an "AS IS" BASIS,
/// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
/// See the License for the specific language governing permissions and
/// limitations under the License.

#include "ns_error.h"

enum prim_t
{
  U8    = 0,
  U16   = 1,
  U32   = 2,
  U64   = 3,
  I8    = 4,
  I16   = 5,
  I32   = 6,
  I64   = 7,
  F16   = 8,
  F32   = 9,
  F64   = 10,
  F128  = 11,
  CF32  = 12,
  CF64  = 13,
  CF128 = 14,
  CF256 = 15,
  CI16  = 16,
  CI32  = 17,
  CI64  = 18,
  CI128 = 19,
  CU16  = 20,
  CU32  = 21,
  CU64  = 22,
  CU128 = 23,
} p;

struct prim_cast
{
  enum prim_t from;
  enum prim_t to;
};

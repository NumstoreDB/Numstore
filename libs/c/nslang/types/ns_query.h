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

#ifndef NS_QUERY_H
#define NS_QUERY_H

#include "ns_stdtypes.h"
#include "ns_stride.h"
#include "ns_string.h"
#include "types/ns_types.h"

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

enum query_type
{
  // Array Operations
  QT_READ,
  QT_WRITE,
  QT_INSERT,
  QT_REMOVE,

  // Variable Operations
  QT_CREATE,
  QT_DELETE,
  QT_GET,

  // Meta Operations
  QT_EXIT,
  QT_HELP,
};

struct read_query
{
  struct string      name;
  struct user_stride ustr;
};

struct write_query
{
  struct string      name;
  struct user_stride ustr;
};

struct insert_query
{
  struct string name;
  sb_size       ofst;
  b_size        len;
};

struct remove_query
{
  struct string      name;
  struct user_stride ustr;
};

struct create_query
{
  struct string name;
  struct type   type;
};

struct delete_query
{
  struct string name;
  bool          if_exists;
};

struct get_query
{
  struct string name;
  bool          if_exists;
};

struct help_query
{
  bool            has_command;
  enum query_type command;
};

struct query
{
  enum query_type type;

  union {
    // Array Operations
    struct read_query   read;

    struct write_query  write;

    struct insert_query insert;

    struct remove_query remove;

    // Variable Operations
    struct create_query create;

    struct delete_query del;

    struct get_query    get;

    // Meta Operations
    struct help_query   help;
  };
};

bool query_equal (const struct query *left, const struct query *right);

// Turns any query with a variable in it into the get query for that variable
//
// if_exists carries over from delete and get. It's false for the rest -
// they expect the variable to be there
err_t query_to_get (struct query *dest, const struct query *q, error *e);

sb_size ns_query_fcompile (
    struct arena_alloc *alloc, // Where to allocate query
    const char         *fmt,   // Format string
    va_list             ap,    // Var args
    struct query       *q,     // destination
    error              *e
);

#ifdef __cplusplus
}
#endif

#endif

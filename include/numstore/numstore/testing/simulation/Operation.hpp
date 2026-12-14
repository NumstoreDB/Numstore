#pragma once

#include "numstore/core/Error.hpp"
#include "numstore/core/csx_assert.h"
#include "numstore/core/stdtypes.h"
#include "numstore/core/stride.h"
#include "numstore/numstore/testing/simulation/NumstoreMeta.hpp"

#include <cstring>
#include <random>
#include <string>

namespace numstore {

enum OperationActionType
{
  NSS_BEGIN_TXN,
  NSS_COMMIT_TXN,
  NSS_ROLLBACK_TXN,

  NSS_CRASH_AND_REOPEN,
  NSS_CLOSE_AND_REOPEN,

  NSS_CREATE_AND_SWAP_IF_EMPTY,

  NSS_SWITCH,
  NSS_DELETE_CURRENT_VARIABLE_AND_SWITCH,

  NSS_INSERT,
  NSS_REMOVE,
  NSS_READ,
  NSS_WRITE,

  NSS_AT_LEN,

  NSS_NONE_AVAILABLE,
};

struct Operation
{

  OperationActionType type;

  union {
    struct
    {
    } empty;

    struct
    {
      const std::string &name;
      const std::string &type;
    } op_create;

    struct
    {
      const std::string &next;
    } op_switch;

    struct
    {
      const std::string &next;
    } op_delete;

    struct
    {
      b_size ofst;
      b_size nelems;
    } op_insert;

    struct
    {
      struct stride str;
    } op_remove;

    struct
    {
      struct stride str;
    } op_read;

    struct
    {
      struct stride str;
    } op_write;
  };

 private:
  Operation (OperationActionType type) : type (type), empty ()
  {}

 public:
  static Operation
  begin ()
  {
    return Operation (OperationActionType::NSS_BEGIN_TXN);
  }

  static Operation
  commit ()
  {
    return Operation (OperationActionType::NSS_COMMIT_TXN);
  }

  static Operation
  rollback ()
  {
    return Operation (OperationActionType::NSS_ROLLBACK_TXN);
  }

  static Operation
  crash_and_reopen ()
  {
    return Operation (OperationActionType::NSS_CRASH_AND_REOPEN);
  }

  static Operation
  close_and_reopen ()
  {
    return Operation (OperationActionType::NSS_CLOSE_AND_REOPEN);
  }

  static Operation
  create ()
  {
    return Operation (OperationActionType::NSS_CREATE_AND_SWAP_IF_EMPTY);
  }

  static Operation
  switch_op ()
  {
    return Operation (OperationActionType::NSS_SWITCH);
  }

  static Operation
  delete_op ()
  {
    return Operation (OperationActionType::NSS_DELETE_CURRENT_VARIABLE_AND_SWITCH);
  }

  static Operation
  insert ()
  {
    return Operation (OperationActionType::NSS_INSERT);
  }

  static Operation
  remove ()
  {
    return Operation (OperationActionType::NSS_REMOVE);
  }

  static Operation
  read ()
  {
    return Operation (OperationActionType::NSS_READ);
  }

  static Operation
  write ()
  {
    return Operation (OperationActionType::NSS_WRITE);
  }
};

} // namespace numstore

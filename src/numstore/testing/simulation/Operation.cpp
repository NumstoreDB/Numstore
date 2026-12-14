#include "numstore/numstore/testing/simulation/Operation.hpp"

namespace numstore {

Operation
RandomOperationGenerator::rand_begin ()
{
  return Operation::begin ();
}

Operation
RandomOperationGenerator::rand_commit ()
{
  return Operation::commit ();
}

Operation
RandomOperationGenerator::rand_rollback ()
{
  return Operation::rollback ();
}

Operation
RandomOperationGenerator::rand_crash_and_reopen ()
{
  return Operation::crash_and_reopen ();
}

Operation
RandomOperationGenerator::rand_close_and_reopen ()
{
  return Operation::close_and_reopen ();
}

Operation
RandomOperationGenerator::rand_create ()
{
  return Operation::create ();
}

Operation
RandomOperationGenerator::rand_switch ()
{
  return Operation::switch_op ();
}

Operation
RandomOperationGenerator::rand_delete ()
{
  return Operation::delete_op ();
}

Operation
RandomOperationGenerator::rand_insert ()
{
  return Operation::insert ();
}

Operation
RandomOperationGenerator::rand_remove ()
{
  return Operation::remove ();
}

Operation
RandomOperationGenerator::rand_read ()
{
  return Operation::read ();
}

Operation
RandomOperationGenerator::rand_write ()
{
  return Operation::write ();
}

// Random operations
Operation
RandomOperationGenerator::rand_operation ()
{
  std::uniform_int_distribution<size_t> dist (0, OperationActionType::NSS_AT_LEN);
  OperationActionType                   type = static_cast<OperationActionType> (dist (gen));

  switch (type) {
    case OperationActionType::NSS_BEGIN_TXN: {
      return rand_begin ();
    }
    case OperationActionType::NSS_COMMIT_TXN: {
      return rand_commit ();
    }
    case OperationActionType::NSS_ROLLBACK_TXN: {
      return rand_rollback ();
    }

    case OperationActionType::NSS_CRASH_AND_REOPEN: {
      return rand_crash_and_reopen ();
    }
    case OperationActionType::NSS_CLOSE_AND_REOPEN: {
      return rand_close_and_reopen ();
    }

    case OperationActionType::NSS_CREATE_AND_SWAP_IF_EMPTY: {
      return rand_create ();
    }

    case OperationActionType::NSS_SWITCH: {
      return rand_switch ();
    }
    case OperationActionType::NSS_DELETE_CURRENT_VARIABLE_AND_SWITCH: {
      return rand_delete ();
    }

    case OperationActionType::NSS_INSERT: {
      return rand_insert ();
    }
    case OperationActionType::NSS_REMOVE: {
      return rand_remove ();
    }
    case OperationActionType::NSS_READ: {
      return rand_read ();
    }
    case OperationActionType::NSS_WRITE: {
      return rand_write ();
    }

    case OperationActionType::NSS_AT_LEN:
    case OperationActionType::NSS_NONE_AVAILABLE: {
      UNREACHABLE ();
    }
  }
}

} // namespace numstore

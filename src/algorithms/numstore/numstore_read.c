#include "numstore/algorithms/numstore/numstore_algorithms.h"
#include "numstore/algorithms/rope/rope_algorithms.h"
#include "numstore/core/error.h"

sb_size
numstore_read (
    struct pager      *p,
    struct txn        *tx,
    struct variable   *var,
    struct user_stride ustr,
    struct stream     *dest,
    error             *e
)
{
  DBG_ASSERT (pager, p);
  DBG_ASSERT (ns_txn, tx);
  DBG_ASSERT (variable, var);
  DBG_ASSERT (user_stride, &ustr);
  DBG_ASSERT (stream, dest);
  DBG_ASSERT (clean_error, e);

  // Resolve sizes
  t_size tsize = type_byte_size (var->dtype);
  ASSERT (var->nbytes % tsize == 0); // Variable is valid (from assert)
  b_size        len = var->nbytes / tsize;

  // Resolve length based on the stride
  struct stride stride; // Resolved stride
  if (stride_resolve (&stride, ustr, len, e) < 0) {
    return error_trace (e);
  }

  // The step started as a positive i64, so it fits in sb_size
  ASSERT (stride.stride <= (u64)I64_MAX);

  // An empty range - the rope takes nelem == 0 as "no limit"
  if (stride.nelems == 0) {
    return 0;
  }

  return ns_rope_read (
      (struct ns_read_params){
          .p      = p,
          .dest   = dest,
          .tx     = tx,
          .root   = var->rpt_root,
          .size   = tsize,
          .bofst  = tsize * stride.start,
          .stride = (sb_size)stride.stride,
          .nelem  = stride.nelems,
      },
      e
  );
}

#include "numstore/core/os/malloc.h"
#include "numstore/core/os/os.h"
#include "numstore/nscore/wal/wal.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void
print_usage (FILE *out, const char *prog)
{
  fprintf (
      out,
      "Usage: %s FNAME\n"
      "\n"
      "Read every record out of the write-ahead log FNAME in order and\n"
      "print a short header summary of each at LOG_INFO. Build with a\n"
      "higher I_LOG_LEVEL (the default is LOG_ERROR) to see the output.\n"
      "\n"
      "Arguments:\n"
      "  FNAME   path to a numstore WAL file (e.g. mydb.db.wal)\n"
      "\n"
      "Examples:\n"
      "  %s mydb.db.wal                # print every WAL record header\n",
      prog,
      prog
  );
}

static err_t
wal_print_func (struct wal_rec_hdr_read *log, lsn l, MAYBE_UNUSED void *ctx, MAYBE_UNUSED error *e)
{
  i_print_wal_rec_hdr_read_light (log, l);
  return SUCCESS;
}

static void
walf_print (const char *fname)
{
  error       e = error_create ();

  struct i_os os;
  if (system_os_create (default_mem (), &os, &e) < 0) {
    error_log_consume (&e);
    return;
  }

  struct wal *wf = wal_open (fname, default_mem (), os, &e);

  if (wf == NULL) {
    error_log_consume (&e);
    system_os_free (os);
    return;
  }

  if (wal_forward_scan (wf, LSN_NULL, wal_print_func, NULL, &e) < 0) {
    error_log_consume (&e);
  }

  if (wal_close (wf, &e) < 0) {
    error_log_consume (&e);
  }
  system_os_free (os);
}

int
main (const int argc, char **argv)
{
  if (argc == 2 && (strcmp (argv[1], "-h") == 0 || strcmp (argv[1], "--help") == 0)) {
    print_usage (stdout, argv[0]);
    return 0;
  }

  if (argc != 2) {
    print_usage (stderr, argv[0]);
    return -1;
  }

  char *fname = argv[1];

  walf_print (fname);

  return 0;
}

#include "numstore/core/logging.h"
#include "numstore/core/os/malloc.h"
#include "numstore/core/os/os.h"
#include "numstore/disk_pager/file_pager.h"
#include "numstore/page/page.h"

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
      "Print every page in FNAME at LOG_INFO, reading pages directly off the\n"
      "file pager with no pager-level validation (unlike %s, which goes\n"
      "through the full pager and checks page types). Build with a higher\n"
      "I_LOG_LEVEL (the default is LOG_ERROR) to see the output.\n"
      "\n"
      "Arguments:\n"
      "  FNAME   path to a numstore database file\n"
      "\n"
      "Examples:\n"
      "  %s mydb.db                    # print every raw page in mydb.db\n",
      prog,
      "ns_nspprint",
      prog
  );
}

static void
simple_page_print_one (struct file_pager *p, const pgno pg, error *e)
{
  page raw;
  raw.pg = pg;

  if (fpgr_read (p, raw.raw, pg, e) < 0) {
    error_log_consume (e);
    return;
  }

  i_log_page (LOG_INFO, &raw);
}

static void
simple_page_print (const char *fname)
{
  error       e = error_create ();

  struct i_os os;
  if (system_os_create (default_mem (), &os, &e) < 0) {
    error_log_consume (&e);
    return;
  }

  struct file_pager *fp = fpgr_open (fname, default_mem (), os, 0, &e);
  if (fp == NULL) {
    error_log_consume (&e);
    system_os_free (os);
    return;
  }

  for (u32 i = 0; i < fpgr_get_npages (fp); ++i) {
    simple_page_print_one (fp, i, &e);
  }

  if (fpgr_close (fp, &e) < 0) {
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

  simple_page_print (fname);

  return 0;
}

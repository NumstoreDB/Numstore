#include "numstore/algorithms/var/var_algorithms.h"
#include "numstore/core/error.h"
#include "numstore/core/string.h"
#include "numstore/nslang/types/variables.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct args
{
  const char *dbname;
  const char *filter; // NULL if not supplied
};

static void
usage (FILE *out, const char *prog)
{
  fprintf (
      out,
      "Usage: %s DBNAME [FILTER]\n"
      "\n"
      "Print every variable in DBNAME as a JSON array on stdout. If FILTER\n"
      "is given, only variables whose name contains FILTER as a substring\n"
      "are printed.\n"
      "\n"
      "Arguments:\n"
      "  DBNAME   path to a numstore database file\n"
      "  FILTER   optional substring to match against variable names\n"
      "\n"
      "Examples:\n"
      "  %s mydb.db                    # print every variable in mydb.db\n"
      "  %s mydb.db user_               # print only variables matching 'user_'\n",
      prog,
      prog,
      prog
  );
}

static int
parse_args (struct args *dest, const int argc, char **argv)
{
  if (argc == 2 && (strcmp (argv[1], "-h") == 0 || strcmp (argv[1], "--help") == 0)) {
    usage (stdout, argv[0]);
    exit (EXIT_SUCCESS);
  }

  if (argc < 2 || argc > 3) {
    return -1;
  }

  dest->dbname = argv[1];
  dest->filter = argc == 3 ? argv[2] : NULL;

  if (dest->dbname[0] == '\0') {
    return -1;
  }

  return 0;
}

static err_t
print_variable (struct variable *var, void *ctx, error *e)
{
  struct args *args = ctx;

  if (args->filter == NULL || string_contains (var->vname, strfcstr (args->filter))) {
    if (i_print_variable (var, e) < 0) {
      return error_trace (e);
    }
    printf (",");
  }

  return SUCCESS;
}

int
main (const int argc, char **argv)
{
  struct args args;

  if (parse_args (&args, argc, argv) != 0) {
    usage (stderr, argc > 0 ? argv[0] : "print_all_vars");
    return EXIT_FAILURE;
  }

  error       e = error_create ();

  struct i_os os;
  if (system_os_create (default_mem (), &os, &e) < 0) {
    error_log_consume (&e);
    return EXIT_FAILURE;
  }

  struct pager *p = pgr_open (args.dbname, default_mem (), os, &e);
  if (p == NULL) {
    error_log_consume (&e);
    system_os_free (os);
    return -1;
  }

  printf ("[\n");
  if (ns_visit_variables (p, print_variable, &args, &e) < 0) {
    // Already failing - report the visit error, not the close
    (void)pgr_close (p, &e);
    system_os_free (os);
    return error_trace (&e);
  }
  printf ("null ]\n");

  if (pgr_close (p, &e) < 0) {
    error_log_consume (&e);
  }
  system_os_free (os);

  return EXIT_SUCCESS;
}

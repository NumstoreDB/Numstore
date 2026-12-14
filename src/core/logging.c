#include "numstore/core/logging.h"

#include "numstore/core/testing.h"

#include <stdarg.h>

////////////////////////////////////////////////////////////
// LOGGING
void
i_log_internal (const char *prefix, const char *color, const char *fmt, ...)
{
  va_list args;
  va_start (args, fmt);
  fprintf (stdout, "%s[%-8.8s]: ", color, prefix);
  vfprintf (stdout, fmt, args);
  fprintf (stdout, "%s", RESET);
  va_end (args);
}

void
i_printf (const char *fmt, ...)
{
  va_list args;
  va_start (args, fmt);
  vfprintf (stdout, fmt, args);
  va_end (args);
}

void
i_log_flush (void)
{
  fflush (stdout);
}

////////////////////////////////////////////////////////////
// JSON PRINTING

void
print_json_start (void)
{
  fputs ("{", stdout);
}

void
print_entry (const char *key, const char *value)
{
  printf ("\"%s\":%s,", key, value);
}

void
print_last_entry (const char *key, const char *value)
{
  printf ("\"%s\":%s", key, value);
}

void
print_json_end (void)
{
  fputs ("}\n", stdout);
}

#ifndef NDEBUG
TEST (i_log)
{
  // Just make sure it doesn't crash
  TEST_CASE ("Smoke test")
  {
    i_log_internal ("FOO", BLUE, "bar: %s %d\n", "biz", 1);
    i_log_flush ();
  }
}

TEST (i_printf)
{
  // Just make sure it doesn't crash
  TEST_CASE ("Smoke test")
  {
    i_printf ("bar: %s %d\n", "biz", 1);
    i_log_flush ();
  }
}
#endif

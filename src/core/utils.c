#include "numstore/core/utils.h"

#include "numstore/core/testing.h"

#include <string.h>

const char *
file_basename (const char *path)
{
  const char *p1 = strrchr (path, '/');
  const char *p2 = strrchr (path, '\\');
  const char *p  = p1 > p2 ? p1 : p2;
  return (p != NULL) ? p + 1 : path;
}

#ifndef NDEBUG
TEST (file_basename)
{
  test_assert (strcmp (file_basename ("foo/bar"), "bar") == 0);
  test_assert (strcmp (file_basename ("/foo/bar/baz.c"), "baz.c") == 0);
  test_assert (strcmp (file_basename ("/foo/bar/"), "") == 0);
  test_assert (strcmp (file_basename ("/"), "") == 0);

  test_assert (strcmp (file_basename ("foo\\bar"), "bar") == 0);
  test_assert (strcmp (file_basename ("C:\\path\\file.txt"), "file.txt") == 0);
  test_assert (strcmp (file_basename ("C:\\"), "") == 0);

  test_assert (strcmp (file_basename ("/mixed\\sep/file"), "file") == 0);
  test_assert (strcmp (file_basename ("mixed/sep\\file.ext"), "file.ext") == 0);

  test_assert (strcmp (file_basename ("filename"), "filename") == 0);
  test_assert (strcmp (file_basename (""), "") == 0);
}
#endif

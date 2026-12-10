#pragma once

#include "os/ns_os.h"

struct Os
{
 public:
  Os () = delete;

 private:
  struct i_os os;
};

struct DefaultOs
{};

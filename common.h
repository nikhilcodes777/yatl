#ifndef clox_common_h
#define clox_common_h
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum ResultType { Ok, Err };
union ResultData {
  char* err_str;
  void* data;
};
typedef struct {
  enum ResultType type;
  union ResultData data;
} Result;

#endif

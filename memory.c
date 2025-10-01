#include "memory.h"
#include <stdlib.h>
// TODO: Use Result Type
void *reallocate(void *pointer, int newSize) {
  if (newSize == 0) {
    free(pointer);
    return NULL;
  }
  void *result = realloc(pointer, newSize);
  if (result == NULL) exit(1);

  return result;
}

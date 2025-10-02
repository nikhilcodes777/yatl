#include "value.h"
#include "common.h"
#include "memory.h"
#include <stdio.h>
#include <stdlib.h>

void initValueArray(ValueArray *array) {
  array->capacity = 0;
  array->values = NULL;
  array->count = 0;
}

void writeValueArray(ValueArray *array, Value value) {
  if (array->capacity < array->count + 1) {
    int oldcapacity = array->capacity;
    array->capacity = GROW_CAPACITY(oldcapacity);
    array->values =
        GROW_ARRAY(Value, array->values, oldcapacity, array->capacity);
  }
  array->values[array->count++] = value;
}
void freeValueArray(ValueArray *array) {
  FREE_ARRAY(Value, array->values, array->count);
  initValueArray(array);
}
void printValue(Value value) { printf("%g" , value); }

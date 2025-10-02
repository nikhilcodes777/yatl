#ifndef yatl_vm_h
#define yatl_vm_h
#include "chunk.h"
#include "common.h"
#include <stdint.h>
#include "value.h"

#define STACK_SIZE 256
typedef struct {
  Chunk *chunk;
  uint8_t* ip;
  Value stack[STACK_SIZE];
  Value* stackTop;
} VM;

typedef enum {
  INTERPRET_OK,
  INTERPRET_COMPILE_ERROR,
  INTERPRET_RUNTIME_ERROR
} InterpretResult;

void initVM();
void freeVM();
void push(Value value);
Value pop();

InterpretResult interpret(Chunk *chunk);

#endif

#include "vm.h"
#include "chunk.h"
#include "common.h"
#include "value.h"
#include <stdio.h>
#ifdef DEBUG_TRACE_EXECUTION
#include "debug.h"
#endif
#define READ_CONSTANT() (vm.chunk->constants.values[READ_BYTE()])

VM vm;
static void resetStack() { vm.stackTop = vm.stack; }
void initVM() { resetStack(); }
void freeVM() {}

static InterpretResult run() {
#define READ_BYTE() (*vm.ip++)
  for (;;) {

#ifdef DEBUG_TRACE_EXECUTION
    printf(ANSI_COLOR_YELLOW "Stack := "  );
    for (Value *slot = vm.stack; slot < vm.stackTop; slot++) {
      printf("[ ");
      printValue(*slot);
      printf(" ] ");
    }
    printf("\n" ANSI_COLOR_RESET);
    disassembleInstruction(vm.chunk, (int)(vm.ip - vm.chunk->code));
#endif
#define BINARY_OP(op)                                                          \
  do {                                                                         \
    double b = pop();                                                          \
    double a = pop();                                                          \
    push(a op b);                                                              \
  } while (false)

    uint8_t instruction;
    switch (instruction = READ_BYTE()) {
    case OP_CONSTANT: {
      Value constant = READ_CONSTANT();
      push(constant);
      printf("-------------------------------------------------------------------------\n");
      break;
    }
    case OP_ADD:
      BINARY_OP(+);
      break;
    case OP_SUB:
      BINARY_OP(-);
      break;
    case OP_MUL:
      BINARY_OP(*);
      break;
    case OP_DIV:
      BINARY_OP(/);
      break;
    case OP_NEGATE: {
      push(-pop());
      break;
    }
    case OP_RETURN: {
      printValue(pop());
      printf("\n");
      return INTERPRET_OK;
    }
    }
  }
#undef BINARY_OP
#undef READ_BYTE
#undef READ_CONSTANT
}

InterpretResult interpret(Chunk *chunk) {
  vm.chunk = chunk;
  vm.ip = vm.chunk->code;
  return run();
}
void push(Value value) {
  *vm.stackTop = value;
  vm.stackTop++;
}
Value pop() {
  vm.stackTop--;
  return *vm.stackTop;
}

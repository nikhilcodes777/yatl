#include "debug.h"
#include "chunk.h"
#include "common.h"
#include <stdio.h>
void disassembleChunk(Chunk *chunk, const char *name) {
  printf("== %s ==\n", name);
  for (int offset = 0; offset < chunk->count;) {
    offset = disassembleInstruction(chunk, offset);
  }
}
static int simpleInstruction(const char *name, int offset) {
  printf(ANSI_COLOR_MAGENTA "%s\n" ANSI_COLOR_RESET, name);
  return offset + 1;
}
static int constantInstruction(const char *name, Chunk *chunk, int offset) {
  uint8_t constant = chunk->code[offset + 1];
  printf(ANSI_COLOR_MAGENTA "%-16s Const* := %3d '" ANSI_COLOR_RESET, name, constant);
  printf(ANSI_COLOR_GREEN "Value := %g" ANSI_COLOR_RESET,chunk->constants.values[constant]);
  printf("'\n");
  return offset + 2;
}
int disassembleInstruction(Chunk *chunk, int offset) {
  printf(ANSI_COLOR_RED "Offset := " "%04d " ANSI_COLOR_RESET, offset);
    printf(ANSI_COLOR_CYAN "Line :=" "%4d " ANSI_COLOR_RESET,chunk->lines[offset]);


  uint8_t instruction = chunk->code[offset];
  switch (instruction) {
  case OP_RETURN:
    return simpleInstruction("OP_RETURN", offset);
  case OP_NEGATE:
    return simpleInstruction("OP_NEGATE", offset);
  case OP_ADD:
    return simpleInstruction("OP_ADD", offset);
  case OP_SUB:
    return simpleInstruction("OP_SUB", offset);
  case OP_MUL:
    return simpleInstruction("OP_MUL", offset);
  case OP_DIV:
    return simpleInstruction("OP_DIV", offset);
  case OP_CONSTANT:
    return constantInstruction("OP_CONSTANT", chunk, offset);
  default:
    printf("Unknown opcode %d\n", instruction);
    return offset + 1;
  }
}

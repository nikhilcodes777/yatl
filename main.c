#include "chunk.h"
#include "debug.h"
int main() {
  Chunk chunk;
  initChunk(&chunk);
  int constant = addConstant(&chunk, 1.2);
  writeChunk(&chunk, OP_CONSTANT, 2);
  writeChunk(&chunk, constant, 2);
  writeChunk(&chunk, OP_RETURN, 2);
  disassembleChunk(&chunk, "test chunk");
  freeChunk(&chunk);
  return 0;
}

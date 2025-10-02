#include "chunk.h"
#include "vm.h"
int main() {
  initVM();
  Chunk chunk;
  initChunk(&chunk);
  int constant = addConstant(&chunk, 3.14);
  writeChunk(&chunk, OP_CONSTANT, 2);
  writeChunk(&chunk, constant, 2);
  constant = addConstant(&chunk, 9.81);
  writeChunk(&chunk, OP_CONSTANT, 2);
  writeChunk(&chunk, constant, 2);
  writeChunk(&chunk, OP_ADD, 2);
  writeChunk(&chunk, OP_RETURN, 2);
  interpret(&chunk);
  freeVM();
  freeChunk(&chunk);
  return 0;
}

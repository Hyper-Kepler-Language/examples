/* A C program linked with the static library `checksum`: the library's code becomes
   part of the program, which needs nothing beside it to run. */

#include <stdio.h>
#include <string.h>
#include "checksum.h"

int main(void) {
    const char *text = "The quick brown fox jumps over the lazy dog";
    uint64_t length = strlen(text);
    printf("crc32   = %08x\n", (unsigned)checksum_crc32((uint8_t *)text, length));
    printf("adler32 = %08x\n", (unsigned)checksum_adler32((uint8_t *)text, length));
    return 0;
}

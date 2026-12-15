/* Adler-32, written in C. `[link] sources` in hkl.toml compiles it into the static
   library `checksum`, where the hkl code calls it. Unlike the names inside the hkl
   code, a function of C keeps its name in the library, so it has a prefix. */

#include <stdint.h>

uint32_t checksum_adler32_update(uint32_t adler, const uint8_t *data, uint64_t length) {
    uint32_t a = adler & 0xffff;
    uint32_t b = adler >> 16;
    for (uint64_t i = 0; i < length; i++) {
        a = (a + data[i]) % 65521;
        b = (b + a) % 65521;
    }
    return (b << 16) | a;
}

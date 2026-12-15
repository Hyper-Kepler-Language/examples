/* A plugin of host.hkl written in C, with the same exports as the hkl plugin
   `shout`. It also exports a variable, which the host finds as data: an hkl library
   exports only functions. */

#include <stdint.h>

#if defined(_WIN32)
#define EXPORTED __declspec(dllexport)
#else
#define EXPORTED __attribute__((visibility("default")))
#endif

EXPORTED int32_t plugin_calls = 0;

EXPORTED int32_t plugin_version(void) {
    return 1;
}

EXPORTED void plugin_transform(uint8_t *text, uint64_t length) {
    plugin_calls += 1;
    for (uint64_t i = 0; i < length; i++) {
        uint8_t c = text[i];
        if (c >= 'a' && c <= 'z') {
            text[i] = 'a' + (c - 'a' + 13) % 26;
        } else if (c >= 'A' && c <= 'Z') {
            text[i] = 'A' + (c - 'A' + 13) % 26;
        }
    }
}

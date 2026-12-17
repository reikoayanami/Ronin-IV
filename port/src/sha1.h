/* RKO (26/09/26 10:45) — SHA-1 mínimo (FIPS 180-1) para identificar el DOL del usuario. */
#ifndef PORT_SHA1_H
#define PORT_SHA1_H
#include <stddef.h>
void sha1_hex(const void* data, size_t len, char out[41]);
#endif

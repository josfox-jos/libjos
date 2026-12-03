#ifndef JOS_C99_FFI_H
#define JOS_C99_FFI_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define LIBJOS_VERSION "0.1.0"
#define JOS_MAX_NAME_SCALARS 128u
#define JOS_MAX_OBJECTIVE_SCALARS 1000u
#define JOS_OK 0
#define JOS_E_NULL 1
#define JOS_E_UTF8 2
#define JOS_E_INVALID_JSON 3
#define JOS_E_INVALID_SCHEMA 4
#define JOS_E_INTEGRITY 5
#define JOS_E_BUFFER_TOO_SMALL 6
#define JOS_E_INTERNAL 7
#define JOS_E_LIMIT 8
typedef int32_t jos_status_t;
/* Non-null valid output; data may be NULL only for zero bytes. */
void jos_sha256_hex(const uint8_t *data, size_t len, char out_hex[65]);
/* Legacy C strings: first NUL ends input. Returns JSON byte count or -1. */
int jos_seal_atom_buf(const char *name, const char *objective, char *out_json, size_t cap, char out_art[69]);
/* Strict UTF-8, byte lengths, embedded NUL preserved. NULL input only at length 0.
 * required includes NUL. NULL out_json with cap=0 queries size (BUFFER_TOO_SMALL).
 * required and out_art must be writable. On error, out_art and any nonempty
 * output buffer start with NUL; required is zero except on insufficient capacity.
 * Inputs, outputs, and required must not overlap; all buffers valid for their lengths.
 * No allocations. Limits count Unicode scalars, not bytes or grapheme clusters.
 */
jos_status_t jos_seal_atom_utf8(const uint8_t *name, size_t name_len,
    const uint8_t *objective, size_t objective_len, char *out_json,
    size_t cap, size_t *required, char out_art[69]);
#ifdef __cplusplus
}
#endif
#endif

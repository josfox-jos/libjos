#include "libjos.h"
#include <stdio.h>
#include <string.h>

static const uint32_t K[64] = {
  0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
  0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
  0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
  0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
  0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
  0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
  0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
  0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2
};
static inline uint32_t rotr(uint32_t x, uint32_t n) { return (x >> n) | (x << (32 - n)); }

static void sha256_block(uint32_t h[8], const uint8_t b[64]) {
  uint32_t w[64];
  for (int i = 0; i < 16; i++)
    w[i] = ((uint32_t)b[i*4]<<24)|((uint32_t)b[i*4+1]<<16)|((uint32_t)b[i*4+2]<<8)|(uint32_t)b[i*4+3];
  for (int i = 16; i < 64; i++) {
    uint32_t s0 = rotr(w[i-15],7)^rotr(w[i-15],18)^(w[i-15]>>3);
    uint32_t s1 = rotr(w[i-2],17)^rotr(w[i-2],19)^(w[i-2]>>10);
    w[i] = w[i-16] + s0 + w[i-7] + s1;
  }
  uint32_t a=h[0],bb=h[1],c=h[2],d=h[3],e=h[4],f=h[5],g=h[6],hh=h[7];
  for (int i = 0; i < 64; i++) {
    uint32_t t1 = hh + (rotr(e,6)^rotr(e,11)^rotr(e,25)) + ((e&f)^((~e)&g)) + K[i] + w[i];
    uint32_t t2 = (rotr(a,2)^rotr(a,13)^rotr(a,22)) + ((a&bb)^(a&c)^(bb&c));
    hh=g; g=f; f=e; e=d+t1; d=c; c=bb; bb=a; a=t1+t2;
  }
  h[0]+=a; h[1]+=bb; h[2]+=c; h[3]+=d; h[4]+=e; h[5]+=f; h[6]+=g; h[7]+=hh;
}

void jos_sha256_hex(const uint8_t *data, size_t len, char out_hex[65]) {
  uint32_t h[8] = {0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
  size_t full = (len / 64) * 64;
  for (size_t i = 0; i < full; i += 64) sha256_block(h, data + i);
  uint8_t tail[128]; memset(tail, 0, sizeof(tail));
  size_t rem = len - full;
  if (rem) memcpy(tail, data + full, rem);
  tail[rem] = 0x80;
  size_t total = (rem < 56) ? 64 : 128;
  uint64_t bits = (uint64_t)len * 8;
  for (int i = 0; i < 8; i++) tail[total - 1 - i] = (uint8_t)(bits >> (i * 8));
  for (size_t i = 0; i < total; i += 64) sha256_block(h, tail + i);
  for (int i = 0; i < 8; i++) snprintf(out_hex + i * 8, 9, "%08x", h[i]);
  out_hex[64] = 0;
}

/* Validate Unicode scalar values, reject overlongs, surrogates and > U+10FFFF. */
static jos_status_t utf8_count(const uint8_t *s, size_t len, size_t *count) {
  size_t i = 0, n = 0;
  if (!s && len) return JOS_E_NULL;
  while (i < len) {
    uint8_t a = s[i++];
    unsigned extra;
    uint8_t lo = 0x80, hi = 0xbf;
    if (a < 0x80) { n++; continue; }
    if (a >= 0xc2 && a <= 0xdf) extra = 1;
    else if (a >= 0xe0 && a <= 0xef) {
      extra = 2;
      if (a == 0xe0) lo = 0xa0;
      if (a == 0xed) hi = 0x9f;
    } else if (a >= 0xf0 && a <= 0xf4) {
      extra = 3;
      if (a == 0xf0) lo = 0x90;
      if (a == 0xf4) hi = 0x8f;
    } else return JOS_E_UTF8;
    if (len - i < extra || s[i] < lo || s[i] > hi) return JOS_E_UTF8;
    for (unsigned j = 1; j < extra; j++)
      if (s[i+j] < 0x80 || s[i+j] > 0xbf) return JOS_E_UTF8;
    i += extra;
    n++;
  }
  *count = n;
  return JOS_OK;
}

static size_t escaped_size(const uint8_t *s, size_t len) {
  size_t n = 0;
  for (size_t i = 0; i < len; i++) {
    uint8_t c = s[i];
    if (c == '"' || c == '\\' || c == 8 || c == 9 || c == 10 || c == 12 || c == 13) n += 2;
    else if (c < 0x20) n += 6;
    else n++;
  }
  return n;
}

static char *escape_into(char *out, const uint8_t *s, size_t len) {
  static const char hex[] = "0123456789abcdef";
  for (size_t i = 0; i < len; i++) {
    uint8_t c = s[i];
    char e = 0;
    switch (c) {
      case '"': e = '"'; break; case '\\': e = '\\'; break;
      case 8: e = 'b'; break; case 9: e = 't'; break; case 10: e = 'n'; break;
      case 12: e = 'f'; break; case 13: e = 'r'; break;
    }
    if (e) { *out++ = '\\'; *out++ = e; }
    else if (c < 0x20) {
      memcpy(out, "\\u00", 4); out += 4; *out++ = hex[c >> 4]; *out++ = hex[c & 15];
    } else { memcpy(out, &c, 1); out++; }
  }
  return out;
}

jos_status_t jos_seal_atom_utf8(const uint8_t *name, size_t name_len,
    const uint8_t *objective, size_t objective_len, char *out_json,
    size_t cap, size_t *required, char out_art[69]) {
  static const char prefix[] = "{\"integrity\":{\"hash\":\"";
  static const char mid[] = "\",\"signature\":\"\"},\"intention\":{\"objective\":\"";
  static const char meta[] = "\"},\"jos\":{\"kind\":\"atom\",\"version\":\"2.0.0\"},\"meta\":{\"name\":\"";
  /* Document version is independent of library/package releases. */
  static const char end[] = "\",\"version\":\"0.1.0\"}}";
  size_t nc = 0, oc = 0;
  jos_status_t rc;
  if (required) *required = 0;
  if (out_art) out_art[0] = 0;
  if (out_json && cap) out_json[0] = 0;
  if (!required || !out_art || (!out_json && cap) || (!name && name_len) || (!objective && objective_len)) return JOS_E_NULL;
  /* At most 4 UTF-8 bytes per allowed scalar. Bounds also prevent overflow. */
  if (name_len > 4u * JOS_MAX_NAME_SCALARS || objective_len > 4u * JOS_MAX_OBJECTIVE_SCALARS) return JOS_E_LIMIT;
  rc = utf8_count(name, name_len, &nc); if (rc != JOS_OK) return rc;
  rc = utf8_count(objective, objective_len, &oc); if (rc != JOS_OK) return rc;
  if (nc == 0 || nc > JOS_MAX_NAME_SCALARS || oc > JOS_MAX_OBJECTIVE_SCALARS) return JOS_E_INVALID_SCHEMA;
  size_t pre_len = sizeof(prefix)-1 + sizeof(mid)-1 + sizeof(meta)-1 + sizeof(end)-1
      + escaped_size(name,name_len) + escaped_size(objective,objective_len);
  /* 71 bytes = sha256: + lowercase digest. */
  *required = pre_len + 71 + 1;
  if (!out_json || cap < *required) return JOS_E_BUFFER_TOO_SMALL;
  char *p = out_json;
  memcpy(p,prefix,sizeof(prefix)-1); p += sizeof(prefix)-1;
  memcpy(p,mid,sizeof(mid)-1); p += sizeof(mid)-1;
  p = escape_into(p,objective,objective_len);
  memcpy(p,meta,sizeof(meta)-1); p += sizeof(meta)-1;
  p = escape_into(p,name,name_len);
  memcpy(p,end,sizeof(end));
  char hex[65];
  jos_sha256_hex((const uint8_t*)out_json,pre_len,hex);
  p = out_json + sizeof(prefix)-1;
  memmove(p+71,p,pre_len-(sizeof(prefix)-1)+1);
  memcpy(p,"sha256:",7); memcpy(p+7,hex,64);
  memcpy(out_art,"art_",4); memcpy(out_art+4,hex,65);
  return JOS_OK;
}

int jos_seal_atom_buf(const char *name, const char *objective, char *out_json, size_t cap, char out_art[69]) {
  size_t required = 0;
  if (!name || !objective) {
    if (out_json && cap) out_json[0] = 0;
    if (out_art) out_art[0] = 0;
    return -1;
  }
  jos_status_t rc = jos_seal_atom_utf8((const uint8_t*)name,strlen(name),
      (const uint8_t*)objective,strlen(objective),out_json,cap,&required,out_art);
  return rc == JOS_OK ? (int)(required-1) : -1;
}

#include "libjos.h"
#include <stdio.h>
int main(void) {
  char json[1024], art[69];
  int rc = jos_seal_atom_buf("voice-payment-guard", "max_mxn=500", json, sizeof(json), art);
  if (rc <= 0) return 1;
  printf("%s\n%s\n", art, json);
  return 0;
}

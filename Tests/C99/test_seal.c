#include "libjos.h"
#include <string.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "failed: %s\n", #x); return 1; } } while(0)
int main(void) {
  char json[8192], art[69]; size_t required=0;
  static const uint8_t bad[] = {0xff};
  static const uint8_t embedded[] = {'a',0,'b'};
  CHECK(jos_seal_atom_buf("polyglot-hello","Verify cross-language parity",json,sizeof(json),art)>0);
  CHECK(strcmp(art,"art_45ac00c1e435f7374bb364a0aca4eb34bb19ea164b40769b4991e745dbb4bca9")==0);
  CHECK(strstr(json,"\"signature\":\"\"") != NULL);
  CHECK(jos_seal_atom_utf8(bad,1,embedded,3,json,sizeof(json),&required,art)==JOS_E_UTF8);
  CHECK(required==0 && json[0]==0 && art[0]==0);
  CHECK(jos_seal_atom_utf8(embedded,3,embedded,3,NULL,0,&required,art)==JOS_E_BUFFER_TOO_SMALL);
  CHECK(required>0 && art[0]==0);
  CHECK(jos_seal_atom_utf8(embedded,3,embedded,3,json,required-1,&required,art)==JOS_E_BUFFER_TOO_SMALL);
  CHECK(json[0]==0 && art[0]==0);
  CHECK(jos_seal_atom_utf8(embedded,3,embedded,3,json,required,&required,art)==JOS_OK);
  CHECK(strstr(json,"a\\u0000b") != NULL);
  CHECK(jos_seal_atom_buf("", "x",json,sizeof(json),art)==-1);
  puts("C99 regression PASS");
  return 0;
}

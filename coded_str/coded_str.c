#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "coded_str.h"
#include "malloccp.h"

struct coded_str {
  const char *s;
  int code;
};

coded_str *coded_str_init(const char *s, int code) {
  if (s == nullptr) {
    return nullptr;
  }
  coded_str *p = malloc(sizeof *p);
  if (p == nullptr) {
    return nullptr;
  }
  p->s = s;
  p->code = code;
  return p;
}

void coded_str_dispose(coded_str **csptr) {
  if (*csptr == nullptr) {
    return;
  }
  free(*csptr);
  *csptr = nullptr;
}

char *coded_str_value(coded_str *cs) {
  return (char *) cs->s;
}

int coded_str_code(coded_str *cs) {
  return cs->code;
}

int coded_str_compar(coded_str *cs1, coded_str *cs2) {
  return cs1->code - cs2->code;
}

void coded_str_display(coded_str *cs) {
  printf("%s", cs->s);
}

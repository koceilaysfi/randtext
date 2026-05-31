#include <stdint.h>
#include <stdio.h>
#include "vec.h"
#include "malloccp.h"

#define CAPACITY_MIN 1
#define CAPACITY_MUL 2

struct vec {
  const void **aref;
  size_t capacity;
  size_t length;
};

vec *vec_empty() {
  vec *p = malloc(sizeof *p);
  const void **aref = malloc(CAPACITY_MIN * sizeof *aref);
  if (p == nullptr || aref == nullptr) {
    free(p);
    free(aref);
    return nullptr;
  }
  p->aref = aref;
  p->capacity = CAPACITY_MIN;
  p->length = 0;
  return p;
}

void vec_dispose(vec **vptr) {
  if (*vptr == nullptr) {
    return;
  }
  free((*vptr)->aref);
  free(*vptr);
  *vptr = nullptr;
}

bool vec_is_empty(vec *v) {
  return v->length == 0;
}

void *vec_put(vec *v, const void *ref) {
  if (ref == nullptr) {
    return nullptr;
  }
  if (v->length == v->capacity) {
    if (CAPACITY_MUL > PTRDIFF_MAX / v->capacity / sizeof(*v->aref)) {
      return nullptr;
    }
    const void **a = realloc(v->aref,
          CAPACITY_MUL * v->capacity * sizeof(*v->aref));
    if (a == nullptr) {
      return nullptr;
    }
    v->aref = a;
    v->capacity *= CAPACITY_MUL;
  }
  v->aref[v->length] = ref;
  ++v->length;
  return (void *) ref;
}

size_t vec_count(vec *v) {
  return v->length;
}

void *vec_rand(vec *v) {
  if (v->length == 0) {
    return nullptr;
  }
  size_t k = (size_t) ((double) rand() / (RAND_MAX + 1.0) * (double) v->length);
  return (void *) v->aref[k];
}

void vec_display(vec *v, void (*put)(const void *ref)) {
  size_t k = 0;
  while (k < v->length) {
    put(v->aref[k]);
    ++k;
  }
}

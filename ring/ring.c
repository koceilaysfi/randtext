#include <stdint.h>
#include <stdio.h>
#include "ring.h"
#include "malloccp.h"

struct ring {
  const void **aref;
  size_t capacity;
  size_t first_index;
};

ring *ring_init(size_t capacity, const void *ref) {
  if (ref == nullptr || capacity == 0) {
    return nullptr;
  }
  if (capacity > PTRDIFF_MAX / sizeof(const void *)) {
    return nullptr;
  }
  ring *p = malloc(sizeof *p);
  const void **aref = malloc(capacity * sizeof *aref);
  if (p == nullptr || aref == nullptr) {
    free(p);
    free(aref);
    return nullptr;
  }
  size_t k = 0;
  while (k < capacity) {
    aref[k] = ref;
    ++k;
  }
  p->aref = aref;
  p->first_index = 0;
  p->capacity = capacity;
  return p;
}

void ring_dispose(ring **rptr) {
  if (*rptr == nullptr) {
    return;
  }
  free((*rptr)->aref);
  free(*rptr);
  *rptr = nullptr;
}

void *ring_add(ring *r, const void *ref) {
  if (ref == nullptr) {
    return nullptr;
  }
  const void *removed_ref = r->aref[r->first_index];
  r->aref[r->first_index] = ref;
  r->first_index = (r->first_index + 1) % r->capacity;
  return (void *) removed_ref;
}

void *ring_value(ring *r, size_t k) {
  if (k >= r->capacity) {
    return nullptr;
  }
  return (void *) r->aref[(r->first_index + k) % r->capacity];
}

int ring_compar(ring *r1, ring *r2,
    int (*compar)(const void *, const void *)) {
  size_t k = 0;
  int c = 0;
  while (k < r1->capacity && k < r2->capacity
      && (c = compar(ring_value(r1, k), ring_value(r2, k))) == 0) {
    ++k;
  }
  return c;
}

ring *ring_clone(ring *r) {
  ring *cloned_r = ring_init(r->capacity, ring_value(r, 0));
  if (cloned_r == nullptr) {
    return nullptr;
  }
  size_t k = 0;
  while (k < r->capacity) {
    ring_add(cloned_r, ring_value(r, k));
    ++k;
  }
  return cloned_r;
}

size_t ring_capacity(ring *r) {
  return r->capacity;
}

void ring_set_all(ring *r, const void *ref) {
  if (ref == nullptr) {
    return;
  }
  r->first_index = 0;
  for (size_t k = 0; k < r->capacity; ++k) {
    r->aref[k] = ref;
  }
}

void ring_display(ring *r, void (*put)(const void *ref)) {
  size_t k = 0;
  while (k < r->capacity) {
    put(ring_value(r, k));
    ++k;
  }
}

#include "hashset.h"
#include "vector.h"

#include <stddef.h>
#include <stdlib.h>
#include <assert.h>

#define ELEM_AT(base, index) (&base->buckets[index])

void HashSetNew(HashSet *h, int elemSize, int numBuckets,
                HashSetHashFunction hashfn, HashSetCompareFunction comparefn, HashSetFreeFunction freefn) {
  assert(elemSize > 0 && numBuckets > 0 && hashfn && comparefn);
  h->elem_len = elemSize;
  h->buckets = malloc(numBuckets * sizeof(Vector));
  for(int i = 0; i < numBuckets; i++) {
    VectorNew(&h->buckets[i], elemSize, freefn, 0);
  }
  h->bucketsLength = numBuckets;
  h->hashfn = hashfn;
  h->comparefn = comparefn;
  h->freefn = freefn;
  h->size = 0;

}

void HashSetDispose(HashSet *h) {
  for(int i = 0; i < h->bucketsLength; i++) {
       VectorDispose(&h->buckets[i]);
  }
  free(h->buckets);
  h->elem_len = 0;
  h->bucketsLength = 0;
  h->hashfn = NULL;
  h->comparefn = NULL;
  h->freefn = NULL;
  h->size = 0;
}

int HashSetCount(const HashSet *h) {
  return h->size;
}

void HashSetEnter(HashSet *h, const void *elemAddr) {
  assert(elemAddr);
  int hashIndex = h->hashfn(elemAddr, h->bucketsLength);
  assert(hashIndex >= 0 && hashIndex < h->bucketsLength);
  Vector *bucket = ELEM_AT(h, hashIndex);
  int elemIndex = VectorSearch(bucket, elemAddr, h->comparefn, 0, false);
  if(elemIndex == -1) {
    VectorAppend(bucket, elemAddr);
    h->size++;
  } else {
    VectorReplace(bucket, elemAddr, elemIndex);
  }
}

void *HashSetLookup(const HashSet *h, const void *elemAddr) {
  assert(elemAddr);
  int hashIndex =  h->hashfn(elemAddr, h->bucketsLength);
  assert(hashIndex >= 0 && hashIndex < h->bucketsLength);
  Vector* bucket = ELEM_AT(h, hashIndex);
  int elemIndex = VectorSearch(bucket, elemAddr, h->comparefn, 0, false);
  if(elemIndex != -1) {
    return (char*)bucket->elems + elemIndex * bucket->elem_len;
  }
  return NULL;
}

void HashSetMap(HashSet *h, HashSetMapFunction mapfn, void *auxData) {
  assert(mapfn);
  for(int i = 0; i < h->bucketsLength; i++) {
    Vector *vec = &h->buckets[i];
    VectorMap(vec, mapfn, auxData);
  }
}

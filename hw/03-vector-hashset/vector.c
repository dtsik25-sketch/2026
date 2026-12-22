#include "vector.h"

#include <stddef.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#define ELEM_AT(base, index) ((char*)base->elems + index * base->elem_len)

const int DEFAULT_CAPACITY = 4;

void VectorNew(Vector *v, int elemSize, VectorFreeFunction freefn, int initialAllocation) {

  assert(elemSize > 0);
  assert(initialAllocation >= 0);
  v->logical_len = 0;
  v->elem_len = elemSize;
  
  
  if(initialAllocation == 0) {
    v->capacity_add = DEFAULT_CAPACITY;
  } else {
    v->capacity_add = initialAllocation;
  }

  v->allocated_len = v->capacity_add;
  v->elems = malloc(v->capacity_add * elemSize);
  v->freeFn = freefn;
}

void VectorDispose(Vector *v) {
  void* ptr = v->elems;
  int bytes = v->elem_len;
  for(int i = 0; i < v->logical_len; i++) {
    if(v->freeFn) {
      v->freeFn(ptr);
    }
    ptr = (char*)ptr + bytes;
  }
  free(v->elems);
  v->logical_len = 0;
  v->elem_len = 0;
  v->allocated_len = 0;
  v->capacity_add = 0;
  v->freeFn = NULL;
}

int VectorLength(const Vector *v) {
  return v->logical_len;
}

void *VectorNth(const Vector *v, int position) {
  assert(position >= 0 && position < v->logical_len);
  int bytes = position * v->elem_len;
  return (char*)v->elems + bytes;
}

void VectorInsert(Vector *v, const void *elemAddr, int position) {
  assert(position >= 0 && position <= v->logical_len);
  if(v->logical_len == v->allocated_len) {
    void* keep = realloc(v->elems, v->elem_len * (v->allocated_len + v->capacity_add));

    if(keep == NULL) {
      return;
    }
    v->elems = keep;
    v->allocated_len = v->allocated_len + v->capacity_add;
  } 
  void* toAdd = (char*)v->elems + position * v->elem_len;
  void* toMove = (char*)toAdd + v->elem_len;
  int size = (v->logical_len - position) * v->elem_len;
  memmove(toMove, toAdd, size);
  memcpy(toAdd, elemAddr, v->elem_len);

  v->logical_len++;
}

void VectorAppend(Vector *v, const void *elemAddr) {

  if(v->logical_len == v->allocated_len) {
    void* keep = realloc(v->elems, v->elem_len * (v->allocated_len + v->capacity_add));
    if(keep == NULL) {
      return;
    }
    v->elems = keep;
    v->allocated_len = v->allocated_len + v->capacity_add;
  } 
  void* toAdd = (char*)v->elems + v->logical_len * v->elem_len;
  memcpy(toAdd, elemAddr, v->elem_len);

  v->logical_len++;
}

void VectorReplace(Vector *v, const void *elemAddr, int position) {
  assert(position >= 0 && position < v->logical_len);
  void* elemDelete = (char*)v->elems + position * v->elem_len;
  if(v->freeFn) {
     v->freeFn(elemDelete);
  }
  memcpy(elemDelete, elemAddr, v->elem_len);
}

void VectorDelete(Vector *v, int position) {
  assert(position >= 0 && position < v->logical_len);
  void* toDelete = ELEM_AT(v, position);
  if(v->freeFn) {
   v->freeFn(toDelete);
  }
  
  if(position < v->logical_len - 1) {
    void* pushLeft = (char*)toDelete + v->elem_len;
    memmove(toDelete, pushLeft, v->elem_len * (v->logical_len - position - 1));
  }
  
  v->logical_len--;
}

int binarySearch(const Vector *v, const void *key, int left, int right, VectorCompareFunction searchfn) {
  if(left > right) {
    return -1;
  }
  int midPoint = left + (right - left) / 2;

  if(searchfn(ELEM_AT(v, midPoint), key) == 0) {
     return midPoint;
  }
  if(searchfn(ELEM_AT(v, midPoint), key) < 0) {
     return binarySearch(v, key, midPoint + 1, right, searchfn);
  }
  return binarySearch(v, key, left, midPoint - 1, searchfn);
}

int VectorSearch(const Vector *v, const void *key, VectorCompareFunction searchfn, int startIndex, bool isSorted) {
  assert(startIndex >= 0 && startIndex <= v->logical_len && key != NULL && searchfn != NULL);
  int index = -1;
  void* startPtr = ELEM_AT(v, startIndex);
  if(isSorted) {
    index = binarySearch(v, key, startIndex, v->logical_len - 1, searchfn);
  } else {
    for(int i = 0; i < v->logical_len - startIndex; i++) {
      if(searchfn(startPtr, key) == 0) {
        index = startIndex + i;
        break;
      }
      startPtr = (char*)startPtr + v->elem_len;
    }
  }
  return index;
}

void VectorSort(Vector *v, VectorCompareFunction comparefn) {
  assert(comparefn);
  qsort(v->elems, v->logical_len, v->elem_len, comparefn);
}

void VectorMap(Vector *v, VectorMapFunction mapfn, void *auxData) {
  assert(mapfn);
  void* ptr = v->elems;
  for(int i = 0; i < v->logical_len; i++) {
    if(auxData) {
      mapfn(ptr, auxData);
    } else {
      mapfn(ptr, NULL);
    }
    ptr = (char*)ptr + v->elem_len;
  }

}

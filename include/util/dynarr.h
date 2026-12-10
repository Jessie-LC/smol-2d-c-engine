#if !defined _DYNAMIC_ARRAY
#define _DYNAMIC_ARRAY

#include <malloc.h>
#include <stdint.h>

typedef struct DynamicArrayHeader {
    uint32_t count;
    uint32_t capacity;
} dynarrayheader_t;

#define DYN_ARRAY_HEADER(a) (((dynarrayheader_t*)(a))-1)

static void DynamicArrayAllocateOrGrow(void** array, size_t elementSize) {
    if (*array == NULL) {
        *array = malloc(elementSize*8u+sizeof(dynarrayheader_t));
        *array = (void*)(((dynarrayheader_t*)*array)+1);
        dynarrayheader_t* header = (dynarrayheader_t*)(*array)-1;
        header->count    = 0u;
        header->capacity = 8u;
    }
    dynarrayheader_t* header = (dynarrayheader_t*)(*array)-1;
    if (header->count == header->capacity) {
        header->capacity = 2*header->capacity;
        header = (dynarrayheader_t*)realloc((void*)header, elementSize*header->capacity + sizeof(dynarrayheader_t));
        *array = (void*)(header+1);
    }
}

#define DYN_ARRAY_PUSHBACK(a, v) { \
    DynamicArrayAllocateOrGrow((void**)&a, sizeof(*(a))); \
    (a)[DYN_ARRAY_HEADER((a))->count++] = (v); \
}
#define DYN_ARRAY_POP(a) { \
    DYN_ARRAY_HEADER((a))->count--;\
}
#define DYN_ARRAY_FREE(a) { \
    free(DYN_ARRAY_HEADER((a))); \
    (a) = NULL; \
}
#define DYN_ARRAY_LENGTH(a) DYN_ARRAY_HEADER((a))->count

#endif

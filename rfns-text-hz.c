Еще и 
void *RFNAllocateMemory(size_t elemcount, size_t elemsize) {
    void *resultptr = malloc(elemcount * elemsize + 32);
    if (!resultptr) return resultptr;

    *(size_t*)resultptr = elemcount;
    resultptr = ((uint8_t*)resultptr + 8);
    *(size_t*)resultptr = elemsize;
    resultptr = ((uint8_t*)resultptr + 8);
    *(uint64_t*)resultptr = 0xDEAD1337;
    resultptr = ((uint8_t*)resultptr + 16);

    return resultptr;
}

void *RFNAllocateClearMemory(size_t elemcount, size_t elemsize) {
    void *resultptr = RFNAllocateMemory(elemcount, elemsize);
    if (!resultptr) return NULL;
    __builtin_memset(resultptr, 0, elemcount * elemsize);
    return resultptr;
}

void RFNFreeAllocatedMemory(void (*DestructFN)(void *dfnptr), void *ptr) {
    if (!ptr) return;
    if ((uint64_t)(*((uint64_t*)((uint8_t*)ptr - 16))) != 0xDEAD1337) return;
    if (!DestructFN) {
        ptr = ((uint8_t*)ptr - 32);
        free(ptr);
        return;
    }

    size_t elemcount = (size_t)*((size_t*)((uint8_t*)ptr - 16 - 8 - 8));
    size_t elemsize = (size_t)*((size_t*)((uint8_t*)ptr - 16 - 8));

    for (size_t i = 0; i < elemcount; i++) {
        DestructFN((uint8_t*)ptr + (elemsize * i));
    }

    free(((uint8_t*)ptr - 32));
}

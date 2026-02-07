#include "arena.h"

void* init_arena(Arena* a,u32 size){
    void* start = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	if(start == MAP_FAILED){
		return NULL;
	}

	a->buf = start;
    a->capacity = size;
    a->offset = 0;
    a->prev_offset = 0;
    return a->buf;
    
}

void* arena_push(Arena* arena, u32 size){
    if (arena->offset + size > arena->capacity){
		printf("arena overflow, requested %u, available-> %u\n", size, arena->capacity - arena->offset);
        return NULL;
    }
    if(arena->capacity == 0) {
        printf("There is no allocated arena");
    }
    arena->prev_offset = arena->offset;
    arena->offset += size;
    
    //return mmap(&arena->buf[arena->offset], size, 0, 0, 0, 0);
	void* ptr = (char*)arena->buf + arena->offset;
	arena->prev_offset = arena->offset;
	arena->offset += size;

	return ptr;

}

void arena_free_all(Arena* arena){
    munmap(arena->buf, arena->capacity);
	arena->buf = NULL;
	arena->capacity = 0;
	arena->offset = 0;
	arena->prev_offset = 0;
}

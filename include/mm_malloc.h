#ifndef _MM_MALLOC_H_INCLUDED
#define _MM_MALLOC_H_INCLUDED

#ifdef _WIN32
#include <malloc.h> /* has _mm_malloc */
#else
#include <stdlib.h>

static inline void *_mm_malloc(size_t size, size_t align)
{
    void *p;
    int posix_memalign(void **, size_t, size_t);
    return posix_memalign(&p, align < 8 ? 8 : align, size) ? 0 : p;
}
#define _mm_free(p) free(p)
#endif

#endif

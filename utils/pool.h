#ifndef POOL_H
#define POOL_H

#include <stddef.h>

struct Slice{
    const char *value;
    size_t size;
};

typedef struct Slice Slice;
typedef struct Bucket Bucket;
typedef struct Pool Pool;

Slice slice_create(Bucket *bucket, const char *value, size_t size);

Pool pool_create(size_t buckets_size);

void pool_destroy(Pool *pool);

#endif
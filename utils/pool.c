#include "pool.h"
#include "exit.h"
#include <stdlib.h>
#include <string.h>

struct Bucket{
    char *buffer;
    size_t size;
    char *first_available;
};

struct Pool{
    size_t buckets_size;
    Bucket *buckets;
    Bucket *current_bucket;
};

Slice slice_create(Bucket *bucket, const char *value, size_t size) {
    Slice slice;
    slice.size = size;
    memcpy(bucket->first_available, value, slice.size);
    slice.value = bucket->first_available;
    bucket->first_available += slice.size + 1;
    return slice;
}

Pool pool_create(size_t buckets_size){
    if (buckets_size == 0) exit_error("'buckets_size' can not be zero", EXIT_FAILURE);
    Pool pool;
    pool.buckets_size = buckets_size;
    pool.buckets = NULL;
    pool.current_bucket = NULL;
    return pool;
}

Bucket bucket_create(size_t size) {
    Bucket bucket = {0};
    bucket.buffer = malloc( sizeof(char) * size );
    if (bucket.buffer != NULL) {
        bucket.size = size;
        bucket.first_available = bucket.buffer;
    } else exit_out_of_memory(size);
    return bucket;
}
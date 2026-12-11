#include "pool.h"
#include "exit.h"
#include <stdlib.h>
#include <string.h>

const uint64_t FNV_OFFSET_BASIS = 14695981039346656037ULL;
const uint64_t FNV_PRIME = 1099511628211ULL;

uint64_t fnv1a_hash(const char *string, size_t len) {
    uint64_t hash = FNV_OFFSET_BASIS;
    for (size_t index = 0; index < len; ++index) {
        hash ^= (uint8_t) string[index];
        hash *= FNV_PRIME;
    }
    return hash;
}

struct HashTable{ // TODO
    uint64_t hashes;
    Slice *values;
    size_t size;
};

struct Bucket{
    char *buffer;
    size_t size;
    char *first_available;
};

struct Pool{
    size_t buckets_size;
    size_t buckets_count;
    Bucket **buckets; // FIXME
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

void pool_destroy_buckets(Bucket **buckets, size_t count){
    for (size_t index = 0; index < count; ++index){
        bucket_destroy(buckets[index]);
        free(buckets[index]);
    }
}

void pool_destroy(Pool *pool){
    pool_destroy_buckets(pool->buckets, pool->buckets_count);
    free(pool->buckets);
    pool->buckets = NULL;
    pool->current_bucket = NULL;
    pool->buckets_count = 0;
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

void bucket_destroy(Bucket *bucket){
    free(bucket->buffer);
    bucket->buffer = NULL;
    bucket->first_available = NULL;
}
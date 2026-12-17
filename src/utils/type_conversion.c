#include "../lexer.h"
#include <stdlib.h>
#include <string.h>

const char ZERO_CHAR = '0';

int64_t token_slice_to_int(TokenSlice slice) {
    int64_t output = 0;
    for (size_t index = 0; index < slice.len; ++index)
        output = output * 10 + (slice.value[index] - ZERO_CHAR);
    return output;
}

double float_parse_int(TokenSlice *slice, size_t *index) {
    double output = 0.0;
    for (; slice->value[*index] != '.'; ++*index)
        output = output * 10.0 + (slice->value[*index] - ZERO_CHAR);
    return output;
}

double float_parce_frac(TokenSlice *slice, size_t *index, double parsed) {
    double scale = 0.1;
    double output = parsed;
    for (; *index < slice->len; ++*index) {
        output += (slice->value[*index] - ZERO_CHAR) * scale;
        scale *= 0.1;
    }
    return output;
}

double token_slice_to_float(TokenSlice slice) {
    size_t index = 0;
    double output = float_parse_int(&slice, &index);
    output = float_parce_frac(&slice, &index, output);
    return output;
}

bool raw_to_bool(TokenSlice raw) { return raw.value[0] == 't'; }

char raw_to_char(TokenSlice raw) { return raw.value[1]; } // TODO: implement escapes

TokenSlice raw_to_string(TokenSlice raw) { // TODO: implement escapes
    TokenSlice slice;
    slice.len = raw.len - 2;
    char *value;
    if (slice.len == 0) value = NULL;
    else value = safe_allocate(slice.len);
    if (value != NULL) memcpy(value, raw.value + 1, slice.len);
    slice.value = value;
    return slice;
}
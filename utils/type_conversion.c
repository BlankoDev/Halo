#include "../lexer.h"

const char ZERO_CHAR = '0';

int64_t tokenSliceToInt(TokenSlice slice) {
    int64_t output = 0;
    for (size_t index = 0; index < slice.len; ++index)
        output = output * 10 + (slice.value[index] - ZERO_CHAR);
    return output;
}

double floatParseInt(TokenSlice *slice, size_t *index) {
    double output = 0.0;
    for (; slice->value[*index] != '.'; ++*index)
        output = output * 10.0 + (slice->value[*index] - ZERO_CHAR);
    return output;
}

double floatParceFrac(TokenSlice *slice, size_t *index, double parsed) {
    double scale = 0.1;
    double output = parsed;
    for (; index < slice->len; ++*index) {
        output += (slice->value[*index] - ZERO_CHAR) * scale;
        scale *= 0.1;
    }
    return output;
}

double tokenSliceToFloat(TokenSlice slice) {
    size_t index = 0;
    double output = floatParseInt(&slice, &index);
    output = floatParceFrac(&slice, &index, output);
    return output;
}

bool rawToBool(TokenSlice raw) { return raw.value[0] == 't'; }

char rawToChar(TokenSlice raw) { return raw.value[1]; }
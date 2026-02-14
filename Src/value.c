#include "value.h"
#include "dare.h"

void val_array_init(val_array *values, val_config *val_conf) {
    dare_init(values, val_conf);
}

void val_array_deinit(val_array *values) {
    dare_deinit(values);
}

size_t write_value(val_array *values, val *data) {
    return dare_push(values, data);
}

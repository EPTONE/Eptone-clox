#ifndef VALUE_H
    #define VALUE_H

#include "dare.h"

typedef darray val_array;
typedef darray_config val_config;
typedef double val;

void val_array_init(val_array *values, val_config *val_conf);
void val_array_deinit(val_array *values);

size_t write_value(val_array *values, val *data);

#endif /* VALUE_H */

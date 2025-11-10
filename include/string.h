#pragma once
#include <stddef.h>

#define STR_CAPACITY 10
#define STR_GROW 2

typedef struct
{
    char *data;
    size_t length;
    size_t capacity;
} String;

String* creat_string(void);

String* creat_string_with_capacity(size_t capacity);

void grow(String* str);

int read_input(String* string);

void destroy_string(String* string);

#include "../include/string.h"
#include <stdio.h>
#include <stdlib.h>

String* creat_string_with_capacity(size_t capacity)
{
    String* str = malloc(sizeof(String));
    if (str == NULL)
    {
        perror("Memory allocation error");
        exit(1);
    }
    str->capacity = capacity;
    str->data = malloc(str->capacity * sizeof(char));
    if (str->data == NULL)
    {
        free(str);
        perror("Memory allocation error");
        exit(1);
    }

    return str;
}

String* creat_string()
{
    return creat_string_with_capacity(STR_CAPACITY);
}

void grow(String* str)
{
    str->capacity *= STR_GROW;
    char *new_data = realloc(str->data, str->capacity);
    if (new_data == NULL)
    {
        destroy_string(str);
        perror("Memory allocation error");
        exit(1);
    }
    str->data = new_data;
}

int read_input(String* str)
{
    str->length = 0;
    int c;

    while ((c = getchar()) != EOF && c != '\n')
    {
        if (str->length + 1 >= str->capacity)
            grow(str);
        str->data[str->length++] = c;
    }
    str->data[str->length] = '\0';

    return (c == EOF) ? EOF : str->length;
}

void destroy_string(String *str)
{
    free(str->data);
    free(str);
}
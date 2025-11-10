#include "../include/string.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void remove_vowels(const String* input, String* output)
{
    size_t j = 0;
    const char *vowels = "aeiouAEIOU";
    
    for (size_t i = 0; i < input->length; i++)
    {
        char c = input->data[i];
        if (strchr(vowels, c) == NULL)
        {
            if (output->length + 1 >= output->capacity)
                grow(output);
            output->data[j++] = c;
        }
    }
    output->data[j] = '\0';
    output->length = j;
}

int main()
{   
    String* input = creat_string();
    String* output = creat_string();

    while (read_input(input) != EOF)
    {
        remove_vowels(input, output);
        fprintf(stdout,"%s\n", output->data);
        fflush(stdout);
    }

    destroy_string(input);
    destroy_string(output);

    return 0;
}

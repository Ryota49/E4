#ifndef BUFFER_SIZE
# define BUFFER_SIZE 42
#endif

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void    ft_filter(char *result, char *s)
{
    int len_s;
    int i;
    int j;
    int k;

    i = 0;
    len_s = strlen(s);
    while (result[i])
    {
        j = 0;
        while (s[j] && (result[i + j] == s[j]))
            j++;
        if (j == len_s)
        {
            k = 0;
            while (k < len_s)
            {
                write (1, "*", 1);
                k++;
            }
            i = i + len_s;
        }
        else
        {
            write (1, &result[i], 1);
            i++;
        }
    }
}

int main(int argc, char **argv)
{
    char    temp[BUFFER_SIZE];
    char    *result;
    char    *buffer;
    ssize_t bytes;
    int total_read;

    if (argc != 2 || argv[1][0] == '\0')
        return (1);
    total_read = 0;
    result = NULL;
    while ((bytes = read(0, temp, BUFFER_SIZE)) > 0)
    {
        buffer = realloc(result, total_read + bytes + 1);
        if(!buffer)
        {
            free (result);
            perror("realloc");
            return (1);
        }
        result = buffer;
        memmove(result + total_read, temp, bytes);
        total_read = total_read + bytes;
        result[total_read] = '\0';
    }
    if (bytes < 0)
    {
        free (result);
        perror("read");
        return (1);
    }
    if (!result)
        return (0);
    ft_filter(result, argv[1]);
    free (result);
    return (0);
}
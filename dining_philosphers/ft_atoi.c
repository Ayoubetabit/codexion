#include "codexion.h"

int ft_strlen(char *str)
{
    int i;

    i = 0;
    while (str[i])
        i ++;
    return (i);
}

int is_all_num(char *str)
{
    int i;

    i = 0;
    if (str == NULL)
        return (0);
    if (ft_strlen(str) == 0)
        return (0);
    while(str[i]){
        if (str[i] < '0' || str[i] > '9')
            return (0);
        i++;
    }
    return (1);
}

int ft_atoi(char *str){
    int res;
    int i;
    int nbr;

    printf("str --> %s\n", str);
    i = 0;
    res = 0;
    nbr = 0;
    if (is_all_num(str) == 0)
        return (0);
    res = str[i] - '0';
    i ++;
    while(str[i])
    {
        nbr = str[i] - '0';
        res = (res * 10) + nbr;
        i ++;
    }
    return (res);
}
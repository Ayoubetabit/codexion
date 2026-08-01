/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoube <ayoube@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 17:17:13 by ayoube            #+#    #+#             */
/*   Updated: 2026/08/01 17:17:16 by ayoube           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int is_all_num(char *str)
{
    int i;

    i = 0;
    if (str == NULL)
        return (0);
    if (strlen(str) == 0)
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
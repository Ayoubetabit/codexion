/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   function_tools.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 17:17:27 by ayoube            #+#    #+#             */
/*   Updated: 2026/08/08 16:35:55 by atabit           ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "codexion.h"

char *ft_strip(char *str)
{
    int start = 0;
    int end;
    int i;
    char *new;

    while (str[start] == ' ' || str[start] == '\t')
        start++;
    end = strlen(str);
    while (end > start && (str[end - 1] == ' ' || str[end - 1] == '\t'))
        end--;
    new = malloc(end - start + 1);
    if (!new)
        return (NULL);
    i = 0;
    while (start < end)
        new[i++] = str[start++];
    new[i] = '\0';
    return (new);
}

int is_valid_nbr(char *nbr)
{
    char *striped;
    int i;

    striped = ft_strip(nbr);
    i = 0;
    if (striped[i] == '\0')
        return (0);
    // if (striped[0] == '-')
    // {
    //     while ()
    // }
    if (striped[i] == '+' && strlen(striped) > 1)
        i++;
    while(striped[i])
    {
        if (striped[i] < '0' || striped[i] > '9')
            return (0);
        i++;
    }
    return (1);
}

int check_int_max(char *str)
{
    int i;
    char *max_int;

    i = 0;
    max_int = "2147483647";
    if (str[i] == '+')
        i++;
    while (str[i])
        i++;
    if (i < 10)
        return (0);
    if (i > 10)
        return (1);
    i = 0;
    if (str[i] == '+')
        i++;
    while (str[i])
    {
        if (str[i] > max_int[i])
            return (1);
        if (str[i] < max_int[i])
            return (0);
        i++;
    }
    return (0);
}

long long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000LL) + (tv.tv_usec / 1000));
}


void smart_sleep(int time, t_infos *infos)
{
    long long start;

    start = get_time_ms();
    while(get_time_ms() - start < time && sim_state(infos))
        usleep(100);
}

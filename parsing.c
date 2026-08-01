/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoube <ayoube@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/01 17:17:51 by ayoube            #+#    #+#             */
/*   Updated: 2026/08/01 17:17:54 by ayoube           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "codexion.h"

int pars_args(int argc, char **argv)
{
    if (argc != 9)
    {
        fprintf(stderr, "invalid arguments number, required 8 arguments");
        return (0);
    }
    if (strcmp(ft_strip(argv[8]), "edf") != 0 &&
        strcmp(ft_strip(argv[8]), "fifo") != 0)
    {
        printf("last argument (scheduler) must be 'edf' or 'fifo'");
        return (0);
    }
    argc -= 2;
    while (argc >= 1)
    {
        if (is_valid_nbr(argv[argc]) == 0 || check_int_max(argv[argc]))
        {
            printf("Invalid arguments: %s.\n it must be a positive integer.", argv[argc]);
            return (0);
        }
        argc --;
    }
    return (1);
}
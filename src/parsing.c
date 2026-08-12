/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 10:22:07 by atabit            #+#    #+#             */
/*   Updated: 2026/08/09 20:51:59 by atabit           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	check_sched(char *str)
{
	char	*shcedular;

	shcedular = ft_strip(str);
	if (strcmp(shcedular, "edf") != 0
		&& strcmp(shcedular, "fifo") != 0)
	{
		free(shcedular);
		return (1);
	}
	free(shcedular);
	return (0);
}

int	pars_args(int argc, char **argv)
{
	if (argc != 9)
	{
		fprintf(stderr, "invalid arguments number, required 8 arguments\n");
		return (0);
	}
	if (check_sched(argv[8]))
	{
		fprintf(stderr, "last argument (scheduler) must be 'edf' or 'fifo'\n");
		return (0);
	}
	argc -= 2;
	while (argc >= 1)
	{
		if (is_valid_nbr(argv[argc]) == 0 || check_int_max(argv[argc]))
		{
			fprintf(stderr, "Invalid argument: %s\n", argv[argc]);
			return (0);
		}
		argc--;
	}
	return (1);
}

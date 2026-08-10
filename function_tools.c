/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   function_tools.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atabit <atabit@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/09 10:21:14 by atabit            #+#    #+#             */
/*   Updated: 2026/08/09 20:38:04 by atabit           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

char	*ft_strip(char *str)
{
	int		start;
	int		end;
	int		i;
	char	*new;

	start = 0;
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

static int	is_all_zeros(char *nbr)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (nbr[i] && (nbr[i] == '+' || nbr[i] == '-'))
		i += 1;
	while (nbr[i])
	{
		if (nbr[i] == '0')
		{
			i++;
			j++;
		}
		else
			return (0);
	}
	if (j == 0)
		return (0);
	else
	{
		free(nbr);
		return (1);
	}
}

int	is_valid_nbr(char *nbr)
{
	char	*striped;
	int		i;

	striped = ft_strip(nbr);
	i = 0;
	if (striped[i] == '\0')
	{
		free(striped);
		return (0);
	}
	if (is_all_zeros(striped))
		return (1);
	if (striped[i] == '+' && strlen(striped) > 1)
		i++;
	while (striped[i])
	{
		if (striped[i] < '0' || striped[i] > '9')
			{
				free(striped);
				return (0);
			}
		i++;
	}
	free(striped);
	return (1);
}

int	check_int_max(char *str)
{
	long long	nbr;
	int			i;

	nbr = 0;
	i = 0;
	if (str[i] == '+')
		i++;
	while (str[i])
	{
		nbr = (nbr + (str[i] - '0')) * 10;
		if ((nbr / 10) > 2147483647)
			return (1);
		i++;
	}
	return (0);
}

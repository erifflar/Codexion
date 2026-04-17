/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_arg.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 10:44:47 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/17 19:31:28 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int	parse_int(char **argv)
{
	int	i;
	int	j;
	int	value;

	i = 1;
	while (i <= 7)
	{
		j = 0;
		while (argv[i][j])
		{
			if (!ft_isdigit(argv[i][j]))
			{
				printf("Error with argument must be an integer\n");
				return (0);
			}
			value = atoi(argv[i]);
			if (value <= 0)
			{
				printf("Error with value must be positive\n");
				return (0);
			}
			j++;
		}
		i++;
	}
	if (strcmp(argv[8], "fifo") != 0 && strcmp(argv[8], "edf") != 0)
	{
		printf("Error with scheduler choice\n");
		return (0);
	}
	return (1);
}

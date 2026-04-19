/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_arg.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 10:44:47 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/19 14:01:56 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

static int	is_positive_number(char *str)
{
	int	i;
	int	len;

	i = 0;
	if (!str[0])
		return (0);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	len = strlen(str);
	if (len > 10 || (len == 10 && strcmp(str, "2147483647") > 0))
		return (0);
	return (1);
}

static int	check_scheduler(char *str)
{
	if (strcmp(str, "fifo") != 0 && strcmp(str, "edf") != 0)
		return (0);
	return (1);
}

void	better_usleep(long long ms, t_program *prog)
{
	long long	start;

	start = get_time_simulation(prog);
	while (get_time_simulation(prog) - start < ms)
	{
		pthread_mutex_lock(&prog->stop_mutex);
		if (prog->stop)
		{
			pthread_mutex_unlock(&prog->stop_mutex);
			return ;
		}
		pthread_mutex_unlock(&prog->stop_mutex);
		usleep(500);
	}
}

int	parse_int(char **argv)
{
	int	i;

	i = 1;
	while (i <= 7)
	{
		if (!is_positive_number(argv[i]))
		{
			printf("Error: arguments must be positive integers\n");
			return (0);
		}
		i++;
	}
	if (atoi(argv[1]) <= 0)
	{
		printf("Error: number of coders must be greater than 0\n");
		return (0);
	}
	if (!check_scheduler(argv[8]))
	{
		printf("Error: scheduler must be 'fifo' or 'edf'\n");
		return (0);
	}
	return (1);
}

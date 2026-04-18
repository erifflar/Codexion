/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitoring.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/28 16:43:23 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/18 20:54:22 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	validate_compiling(t_coder *cod, t_program *prog)
{
	int		i;
	int		j;
	int		validate;

	j = prog->number_of_coders;
	i = 0;
	validate = 0;
	while (i < j)
	{
		pthread_mutex_lock(&prog->stop_mutex);
		if ((cod[i].compiled >= prog->number_of_compiles_required))
			validate++;
		pthread_mutex_unlock(&prog->stop_mutex);
		i++;
	}
	if (validate == prog->number_of_coders)
		return (1);
	return (0);
}

long	get_time_diff(t_program *prog, int i, struct timeval now)
{
	long	sec;
	long	usec;

	pthread_mutex_lock(&prog->stop_mutex);
	sec = now.tv_sec - prog->coders[i].last_compiled_time.tv_sec;
	usec = now.tv_usec - prog->coders[i].last_compiled_time.tv_usec;
	pthread_mutex_unlock(&prog->stop_mutex);
	return (sec * 1000 + usec / 1000);
}

int	check_burnout(t_program *prog)
{
	struct timeval	now;
	long			time;
	int				i;

	i = 0;
	while (i < prog->number_of_coders)
	{
		gettimeofday(&now, NULL);
		time = get_time_diff(prog, i, now);
		if (time > prog->time_to_burnout)
		{
			stop_prog(prog);
			print("burned out", &prog->coders[i]);
			return (1);
		}
		i++;
	}
	return (0);
}

void	*monitoring(void *arg)
{
	t_program	*prog;

	prog = (t_program *)arg;
	while (get_stop(prog) == 0)
	{
		pthread_mutex_lock(&prog->stop_mutex);
		if (prog->stop)
		{
			pthread_mutex_unlock(&prog->stop_mutex);
			return (NULL);
		}
		pthread_mutex_unlock(&prog->stop_mutex);
		if (check_burnout(prog))
			return (NULL);
		if (validate_compiling(prog->coders, prog))
		{
			stop_prog(prog);
			return (NULL);
		}
		usleep(1000);
	}
	return (NULL);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 12:03:10 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/18 15:58:33 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int	ft_isdigit(int c)
{
	if (c >= 48 && c <= 57)
		return (1);
	return (0);
}

int	print(char *message, t_coder *code)
{
	struct timeval	now;
	long			time;

	pthread_mutex_lock(&code->prog->print_mutex);
	if (get_stop(code->prog) && strcmp(message, "burned out") != 0)
	{
		pthread_mutex_unlock(&code->prog->print_mutex);
		return (0);
	}
	gettimeofday(&now, NULL);
	time = (now.tv_sec - code->prog->start_time.tv_sec) * 1000
		+ (now.tv_usec - code->prog->start_time.tv_usec) / 1000;
	printf("%ld %d %s\n", time, code->id, message);
	pthread_mutex_unlock(&code->prog->print_mutex);
	return (1);
}

int	stop_prog(t_program *prog)
{
	int	i;

	pthread_mutex_lock(&prog->stop_mutex);
	prog->stop = 1;
	pthread_mutex_unlock(&prog->stop_mutex);
	i = 0;
	while (i < prog->number_of_coders)
	{
		pthread_mutex_lock(&prog->coders[i].dongle_l->mutex_lock);
		pthread_cond_broadcast(&prog->coders[i].dongle_l->cond_var);
		pthread_mutex_unlock(&prog->coders[i].dongle_l->mutex_lock);
		i++;
	}
	return (1);
}

int	get_stop(t_program *prog)
{
	int	stop;

	pthread_mutex_lock(&prog->stop_mutex);
	stop = prog->stop;
	pthread_mutex_unlock(&prog->stop_mutex);
	return (stop);
}

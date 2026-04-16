/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 12:03:10 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/16 11:05:46 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int	ft_isdigit(int c)
{
	if (c >= 48 && c <= 57)
		return (1);
	return (0);
}

int print(char *message, coder *code)
{
	struct timeval now;
	long time;

	gettimeofday(&now, NULL);
	time = (now.tv_sec - code->prog->start_time.tv_sec) * 1000 + (now.tv_usec - code->prog->start_time.tv_usec) / 1000;
	printf("%ld %d %s\n", time, code->id, message);
	fflush(stdout);
	return (1);
}

int make_dongle_on_cooldown(dongle *dongles)
{
	pthread_mutex_lock(&dongles->mutex_lock);
	gettimeofday(&dongles->last_used_time, NULL);
    pthread_mutex_unlock(&dongles->mutex_lock);
	return (1);
}

int stop_prog(program *prog)
{
	pthread_mutex_lock(&prog->stop_mutex);
	prog->stop = 1;
	pthread_mutex_unlock(&prog->stop_mutex);
	return (1);
}

int get_stop(program *prog)
{
    int stop;

    pthread_mutex_lock(&prog->stop_mutex);
    stop = prog->stop;
    pthread_mutex_unlock(&prog->stop_mutex);
    return (stop);
}

int routine(coder *code)
{
	usleep(code->prog->time_to_compile * 1000);
	if (get_stop(code->prog))
		return (1);
	code->compiled++;
	gettimeofday(&code->last_compiled_time, NULL);
	print("has compiled", code);
	

	give_back_dongle_fifo(code, code->dongle_l);
	give_back_dongle_fifo(code, code->dongle_r);
	if (get_stop(code->prog))
		return (1);

	usleep(code->prog->time_to_debug * 1000);
	if (get_stop(code->prog))
		return (1);
	code->debugging++;
	print("has debugging", code);

	usleep(code->prog->time_to_refactor * 1000);
	if (get_stop(code->prog))
		return (1);
	code->refactoring++;
	print("has refactoring", code);
	return (1);
}
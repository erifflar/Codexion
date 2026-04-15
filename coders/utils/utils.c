/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 12:03:10 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/15 09:20:58 by erifflar         ###   ########.fr       */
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

int make_dongle_on_cooldown(dongle *dongles, coder *code)
{
	pthread_mutex_lock(&dongles->mutex_lock);
	usleep(code->prog->dongle_cooldown * 1000);
    pthread_mutex_unlock(&dongles->mutex_lock);
	return (1);
}

int stop_prog(coder *code)
{
	pthread_mutex_lock(&code->prog->stop_mutex);
	code->prog->stop = 1;
	pthread_mutex_unlock(&code->prog->stop_mutex);
	return (1);
}

int routine(coder *code)
{
	usleep(code->prog->time_to_compile * 1000);
	code->compiled++;
	print("HAS COMPILED", code);

	give_back_dongle(code, code->dongle_l);
	make_dongle_on_cooldown(code->dongle_l, code);
	give_back_dongle(code, code->dongle_r);
	make_dongle_on_cooldown(code->dongle_r, code);

	usleep(code->prog->time_to_debug * 1000);
	code->debuging++;
	print("HAS DEBUG", code);

	usleep(code->prog->time_to_refactor * 1000);
	code->refactoring++;
	print("HAS REFACTORING", code);
	return (1);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 09:32:09 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/19 14:07:21 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int	routine_fifo(t_coder *code)
{
	if (get_stop(code->prog))
		return (0);
	print("is compiling", code);
	better_usleep(code->prog->time_to_compile, code->prog);
	if (get_stop(code->prog))
		return (0);
	pthread_mutex_lock(&code->prog->stop_mutex);
	code->compiled++;
	gettimeofday(&code->last_compiled_time, NULL);
	pthread_mutex_unlock(&code->prog->stop_mutex);
	give_back_dongle_fifo(code, code->dongle_l);
	give_back_dongle_fifo(code, code->dongle_r);
	if (get_stop(code->prog))
		return (0);
	print("is debugging", code);
	better_usleep(code->prog->time_to_debug, code->prog);
	if (get_stop(code->prog))
		return (0);
	code->debugging++;
	print("is refactoring", code);
	better_usleep(code->prog->time_to_refactor, code->prog);
	if (get_stop(code->prog))
		return (0);
	code->refactoring++;
	return (1);
}

int	routine_edf(t_coder *code)
{
	if (get_stop(code->prog))
		return (1);
	print("is compiling", code);
	better_usleep(code->prog->time_to_compile, code->prog);
	pthread_mutex_lock(&code->prog->stop_mutex);
	code->compiled++;
	gettimeofday(&code->last_compiled_time, NULL);
	pthread_mutex_unlock(&code->prog->stop_mutex);
	give_back_dongle_edf(code, code->dongle_l);
	give_back_dongle_edf(code, code->dongle_r);
	if (get_stop(code->prog))
		return (1);
	print("is debugging", code);
	better_usleep(code->prog->time_to_debug, code->prog);
	if (get_stop(code->prog))
		return (1);
	code->debugging++;
	print("is refactoring", code);
	better_usleep(code->prog->time_to_refactor, code->prog);
	if (get_stop(code->prog))
		return (1);
	code->refactoring++;
	return (1);
}

int	get_time_simulation(t_program *prog)
{
	struct timeval	now;
	long			time;

	gettimeofday(&now, NULL);
	time = (now.tv_sec - prog->start_time.tv_sec) * 1000
		+ (now.tv_usec - prog->start_time.tv_usec) / 1000;
	return (time);
}

int	check_dongle_cooldown(t_dongle *dongle)
{
	struct timeval	now;
	long			elapsed;

	gettimeofday(&now, NULL);
	elapsed = (now.tv_sec - dongle->last_used_time.tv_sec) * 1000
		+ (now.tv_usec - dongle->last_used_time.tv_usec) / 1000;
	return (elapsed >= dongle->cooldown);
}

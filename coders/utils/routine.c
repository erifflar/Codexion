/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 09:32:09 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/17 17:47:23 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int routine_fifo(coder *code)
{
    print("is compiling", code);
	usleep(code->prog->time_to_compile * 1000);
	if (get_stop(code->prog))
		return (0);
	code->compiled++;
	gettimeofday(&code->last_compiled_time, NULL);

	give_back_dongle_fifo(code, code->dongle_l);
	give_back_dongle_fifo(code, code->dongle_r);
	if (get_stop(code->prog))
		return (0);

    print("is debugging", code);
	usleep(code->prog->time_to_debug * 1000);
	if (get_stop(code->prog))
		return (0);
	code->debugging++;
	
	print("is refactoring", code);
	usleep(code->prog->time_to_refactor * 1000);
	if (get_stop(code->prog))
		return (0);
	code->refactoring++;

	return (1);
}

int routine_edf(coder *code)
{
	usleep(1000);
	if (get_stop(code->prog))
		return (1);
    print("is compiling", code);
	usleep(code->prog->time_to_compile * 1000);
	code->compiled++;
	gettimeofday(&code->last_compiled_time, NULL);

	give_back_dongle_edf(code, code->dongle_l);
	give_back_dongle_edf(code, code->dongle_r);
	if (get_stop(code->prog))
		return (1);

	print("is debugging", code);
	usleep(code->prog->time_to_debug * 1000);
	if (get_stop(code->prog))
		return (1);
	code->debugging++;

	print("is refactoring", code);
	usleep(code->prog->time_to_refactor * 1000);
	if (get_stop(code->prog))
		return (1);
	code->refactoring++;

	return (1);
}

int get_time_simulation(program *prog)
{
	struct timeval now;
	long time;

	gettimeofday(&now, NULL);
	time = (now.tv_sec - prog->start_time.tv_sec) * 1000 + (now.tv_usec - prog->start_time.tv_usec) / 1000;
	return (time);
}
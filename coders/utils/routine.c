/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 09:32:09 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/17 10:35:01 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int routine_fifo(coder *code)
{
    print("is compiling", code);
	usleep(code->prog->time_to_compile * 1000);
	if (get_stop(code->prog))
		return (1);
	code->compiled++;
	gettimeofday(&code->last_compiled_time, NULL);

	give_back_dongle_fifo(code, code->dongle_l);
	give_back_dongle_fifo(code, code->dongle_r);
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

int routine_edf(coder *code)
{
    usleep(1000);
    print("is compiling", code);
	usleep(code->prog->time_to_compile * 1000);
	if (get_stop(code->prog))
		return (1);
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
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cooldown.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 19:16:32 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/18 20:33:27 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

long	get_deadline(t_coder *code)
{
	long	last_compile;

	last_compile = code->last_compiled_time.tv_sec * 1000
		+ code->last_compiled_time.tv_usec;
	return (last_compile + code->prog->time_to_burnout);
}

void	*one_coder_fifo(t_coder *code)
{
	take_dongle_fifo(code, code->dongle_l);
	while (get_stop(code->prog) == 0)
		usleep(1000);
	give_back_dongle_fifo(code, code->dongle_l);
	return (NULL);
}

void	*one_coder_edf(t_coder *code)
{
	take_dongle_fifo(code, code->dongle_l);
	while (get_stop(code->prog) == 0)
		usleep(1000);
	give_back_dongle_edf(code, code->dongle_l);
	return (NULL);
}

int	handle_cooldown(t_dongle *dong, t_coder *code)
{
	long	curr_time;
	long	time_to_wait;
	long	time_slept;

	time_slept = 0;
	curr_time = get_time_simulation(code->prog);
	if (curr_time < dong->cooldown)
	{
		time_to_wait = dong->cooldown - curr_time;
		pthread_mutex_unlock(&dong->mutex_lock);
		while (time_slept < time_to_wait && get_stop(code->prog) == 0)
		{
			usleep(1000);
			time_slept++;
		}
		pthread_mutex_lock(&dong->mutex_lock);
	}
	if (get_stop(code->prog))
		return (1);
	return (0);
}

int	handle_edf_cooldown(t_dongle *dong, t_coder *code)
{
	long	curr_time;
	long	time_to_wait;
	long	time_slept;

	time_slept = 0;
	curr_time = get_time_simulation(code->prog);
	if (curr_time < dong->cooldown)
	{
		time_to_wait = dong->cooldown - curr_time;
		pthread_mutex_unlock(&dong->mutex_lock);
		while (time_slept < time_to_wait && get_stop(code->prog) == 0)
		{
			usleep(1000);
			time_slept++;
		}
		pthread_mutex_lock(&dong->mutex_lock);
	}
	if (get_stop(code->prog))
		return (1);
	return (0);
}

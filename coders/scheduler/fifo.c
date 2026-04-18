/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fifo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 15:01:07 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/18 18:57:21 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int	init_fifo_queue(t_dongle *dong, t_coder *code)
{
	if (!dong->coders_queue)
	{
		dong->coders_queue = malloc(sizeof(int) * 2);
		if (!dong->coders_queue)
			return (-1);
		dong->coders_queue[0] = -1;
		dong->coders_queue[1] = -1;
		dong->queue_size = 0;
	}
	if (dong->queue_size == 0)
		dong->coders_queue[dong->queue_size++] = code->id;
	else if (dong->queue_size == 1)
		dong->coders_queue[dong->queue_size++] = code->id;
	else
		return (-1);
	return (0);
}

int	wait_fifo_turn(t_dongle *dong, t_coder *code)
{
	while ((dong->coders_queue[0] != code->id
			|| get_time_simulation(code->prog) < dong->cooldown)
		&& get_stop(code->prog) == 0)
	{
		if (dong->coders_queue[0] == code->id)
		{
			pthread_mutex_unlock(&dong->mutex_lock);
			usleep(500);
			pthread_mutex_lock(&dong->mutex_lock);
		}
		else
		{
			pthread_cond_wait(&dong->cond_var, &dong->mutex_lock);
		}
	}
	if (get_stop(code->prog))
		return (1);
	return (0);
}

int	take_dongle_fifo(t_coder *code, t_dongle *dong)
{
	pthread_mutex_lock(&dong->mutex_lock);
	if (init_fifo_queue(dong, code) == -1)
	{
		pthread_mutex_unlock(&dong->mutex_lock);
		return (-1);
	}
	if (wait_fifo_turn(dong, code))
	{
		pthread_mutex_unlock(&dong->mutex_lock);
		return (1);
	}
	if (handle_cooldown(dong, code))
	{
		pthread_mutex_unlock(&dong->mutex_lock);
		return (1);
	}
	print("has taken a dongle", code);
	code->dongles_owned++;
	pthread_mutex_unlock(&dong->mutex_lock);
	return (0);
}

int	give_back_dongle_fifo(t_coder *code, t_dongle *dong)
{
	long	curr_time;

	pthread_mutex_lock(&dong->mutex_lock);
	curr_time = get_time_simulation(code->prog);
	dong->cooldown = curr_time + code->prog->dongle_cooldown;
	if (dong->coders_queue[0] == code->id)
	{
		if (dong->queue_size == 2)
		{
			dong->coders_queue[0] = dong->coders_queue[1];
			dong->coders_queue[1] = -1;
		}
		else
			dong->coders_queue[0] = -1;
		dong->queue_size--;
	}
	gettimeofday(&dong->last_used_time, NULL);
	pthread_cond_broadcast(&dong->cond_var);
	pthread_mutex_unlock(&dong->mutex_lock);
	return (0);
}

void	*fifo(void *arg)
{
	t_coder	*code;

	code = (t_coder *)arg;
	if (code->id % 2 == 0)
		usleep(1000);
	if (code->prog->number_of_coders == 1)
		return (one_coder_fifo(code));
	while (get_stop(code->prog) == 0)
	{
		if (take_dongle_fifo(code, code->dongle_l) == -1)
			return (NULL);
		if (take_dongle_fifo(code, code->dongle_r) == -1)
		{
			give_back_dongle_fifo(code, code->dongle_l);
			return (NULL);
		}
		if (routine_fifo(code) == 0)
		{
			stop_prog(code->prog);
			return (0);
		}
	}
	return (NULL);
}

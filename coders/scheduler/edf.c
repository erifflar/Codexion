/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   edf.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 15:01:07 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/18 16:21:38 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int	insert_in_queue_edf(t_dongle *dong, t_coder *code)
{
	t_queue	*new_queue;
	t_queue	*temp;
	long	deadline;

	new_queue = malloc(sizeof(t_queue));
	if (!new_queue)
		return (-1);
	deadline = get_deadline(code);
	new_queue->coder_id = code->id;
	new_queue->deadline = deadline;
	new_queue->next = NULL;
	if (!dong->coders_queue_edf)
		dong->coders_queue_edf = new_queue;
	else
	{
		temp = dong->coders_queue_edf;
		while (temp->next && temp->next->deadline <= deadline)
			temp = temp->next;
		new_queue->next = temp->next;
		temp->next = new_queue;
	}
	return (0);
}

int	wait_edf_turn(t_dongle *dong, t_coder *code)
{
	while (dong->coders_queue_edf->coder_id != code->id
		&& get_stop(code->prog) == 0)
	{
		pthread_cond_wait(&dong->cond_var, &dong->mutex_lock);
	}
	if (get_stop(code->prog))
		return (1);
	return (0);
}

int	take_dongle_edf(t_coder *code, t_dongle *dong)
{
	pthread_mutex_lock(&dong->mutex_lock);
	if (insert_in_queue_edf(dong, code) == -1)
	{
		pthread_mutex_unlock(&dong->mutex_lock);
		return (-1);
	}
	if (wait_edf_turn(dong, code))
	{
		pthread_mutex_unlock(&dong->mutex_lock);
		return (1);
	}
	if (handle_edf_cooldown(dong, code))
	{
		pthread_mutex_unlock(&dong->mutex_lock);
		return (1);
	}
	print("has taken a dongle", code);
	code->dongles_owned++;
	pthread_mutex_unlock(&dong->mutex_lock);
	return (0);
}

int	give_back_dongle_edf(t_coder *code, t_dongle *dong)
{
	t_queue	*temp;
	long	curr_time;

	pthread_mutex_lock(&dong->mutex_lock);
	curr_time = get_time_simulation(code->prog);
	dong->cooldown = curr_time + code->prog->dongle_cooldown;
	if (dong->coders_queue_edf
		&& dong->coders_queue_edf->coder_id == code->id)
	{
		temp = dong->coders_queue_edf;
		dong->coders_queue_edf = temp->next;
		free(temp);
	}
	gettimeofday(&dong->last_used_time, NULL);
	pthread_cond_broadcast(&dong->cond_var);
	pthread_mutex_unlock(&dong->mutex_lock);
	return (0);
}

void	*edf(void *arg)
{
	t_coder	*code;

	code = (t_coder *)arg;
	if (code->id % 2 == 0)
		usleep(1000);
	if (code->prog->number_of_coders == 1)
		return (one_coder_edf(code));
	while (get_stop(code->prog) == 0)
	{
		if (take_dongle_edf(code, code->dongle_l) == -1)
			return (NULL);
		if (take_dongle_edf(code, code->dongle_r) == -1)
		{
			give_back_dongle_edf(code, code->dongle_l);
			return (NULL);
		}
		if (routine_edf(code) == 0)
		{
			stop_prog(code->prog);
			return (NULL);
		}
	}
	return (NULL);
}

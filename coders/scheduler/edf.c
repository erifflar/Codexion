/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   edf.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 15:01:07 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/19 15:34:40 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int	insert_in_queue_edf(t_dongle *dong, t_coder *code)
{
	t_queue	*new_q;
	t_queue	*temp;

	new_q = malloc(sizeof(t_queue));
	if (!new_q)
		return (-1);
	new_q->coder_id = code->id;
	new_q->deadline = get_deadline(code);
	new_q->next = NULL;
	if (!dong->coders_queue_edf)
		dong->coders_queue_edf = new_q;
	else
	{
		temp = dong->coders_queue_edf;
		while (temp->next
			&& (temp->next->deadline < new_q->deadline
				|| (temp->next->deadline == new_q->deadline
					&& temp->next->coder_id > new_q->coder_id)))
		{
			temp = temp->next;
		}
		new_q->next = temp->next;
		temp->next = new_q;
	}
	return (0);
}

int	wait_edf_turn(t_dongle *dong, t_coder *code)
{
	while ((dong->coders_queue_edf->coder_id != code->id
			|| get_time_simulation(code->prog) < dong->cooldown)
		&& get_stop(code->prog) == 0)
	{
		if (dong->coders_queue_edf->coder_id == code->id)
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
	print("has taken a dongle", code);
	code->dongles_owned++;
	pthread_mutex_unlock(&dong->mutex_lock);
	return (0);
}

int	give_back_dongle_edf(t_coder *code, t_dongle *dong)
{
	t_queue	*curr;
	t_queue	*prev;

	pthread_mutex_lock(&dong->mutex_lock);
	dong->cooldown = get_time_simulation(code->prog)
		+ code->prog->dongle_cooldown;
	curr = dong->coders_queue_edf;
	prev = NULL;
	while (curr)
	{
		if (curr->coder_id == code->id)
		{
			if (prev)
				prev->next = curr->next;
			else
				dong->coders_queue_edf = curr->next;
			free(curr);
			break ;
		}
		prev = curr;
		curr = curr->next;
	}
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

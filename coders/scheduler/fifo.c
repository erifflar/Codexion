/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fifo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 15:01:07 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/17 11:06:31 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int check_dongle_cooldown(dongle *dongle)
{
	struct timeval now;
	long elapsed;

	pthread_mutex_lock(&dongle->mutex_lock);
	
	gettimeofday(&now, NULL);
	elapsed = (now.tv_sec - dongle->last_used_time.tv_sec) * 1000 + 
	          (now.tv_usec - dongle->last_used_time.tv_usec) / 1000;
	if (elapsed < dongle->cooldown)
	{
		pthread_mutex_unlock(&dongle->mutex_lock);
		usleep((dongle->cooldown - elapsed) * 1000);
		pthread_mutex_lock(&dongle->mutex_lock);
	}
	
	pthread_mutex_unlock(&dongle->mutex_lock);
	return (1);
}

int take_dongle_fifo(coder *code, dongle *dong)
{
    check_dongle_cooldown(dong);
    pthread_mutex_lock(&dong->mutex_lock);
    if (!dong->coders_queue)
    {
        dong->coders_queue = malloc(sizeof(int) * 2);
        if (!dong->coders_queue)
        {
            pthread_mutex_unlock(&dong->mutex_lock);
            return (-1);
        }
        dong->coders_queue[0] = -1;
        dong->coders_queue[1] = -1;
        dong->queue_size = 0;
    }
    if (dong->queue_size == 0)
    {
        dong->coders_queue[0] = code->id;
        dong->queue_size = 1;
    }
    else if (dong->queue_size == 1)
    {
        dong->coders_queue[1] = code->id;
        dong->queue_size = 2;
    }
    else
    {
        pthread_mutex_unlock(&dong->mutex_lock);
        return (-1);
    }
    while (dong->coders_queue[0] != code->id)
    {
        pthread_cond_wait(&dong->cond_var, &dong->mutex_lock);
    }
    if (code->prog->stop) return (1);
    print("has taken a dongle", code);
    code->dongles_owned++;
    pthread_mutex_unlock(&dong->mutex_lock);
    return (0);
}

int give_back_dongle_fifo(coder *code, dongle *dong)
{
    pthread_mutex_lock(&dong->mutex_lock);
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

void *fifo(void *arg)
{
    coder *code;

    code = (coder *)arg;
    while(get_stop(code->prog) == 0)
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
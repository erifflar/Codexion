/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fifo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 15:01:07 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/13 10:45:30 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int take_dongle(coder *code, dongle *dong)
{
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
    printf("%d has taken a dongle\n", code->id);
    fflush(stdout);
    code->dongles_owned++;
    pthread_mutex_unlock(&dong->mutex_lock);
    return (0);
}

int give_back_dongle(coder *code, dongle *dong)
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
    pthread_cond_broadcast(&dong->cond_var);
    pthread_mutex_unlock(&dong->mutex_lock);
    return (0);
}

void *fifo(void *arg)
{
    coder *code;

    code = (coder *)arg;
    while(code->burn_out < code->prog->time_to_burnout)
    {
        if (take_dongle(code, code->dongle_l) == -1)
            return (NULL);
        if (take_dongle(code, code->dongle_l) == -1)
        {
            give_back_dongle(code, code->dongle_l);
            return (NULL);
        }
        usleep(code->prog->time_to_compile * 1000);

        give_back_dongle(code, code->dongle_l);
        give_back_dongle(code, code->dongle_r);

        code->burn_out++;
    }
    
    return (NULL);
}
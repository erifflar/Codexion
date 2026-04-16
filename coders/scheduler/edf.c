/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   edf.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 15:01:07 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/16 13:53:12 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int insert_in_queue_edf(dongle *dong, coder *code)
{
    return (1);
}

int take_dongle_edf(coder *code, dongle *dong)
{
    check_dongle_cooldown(dong);
    pthread_mutex_lock(&dong->mutex_lock);
    
    if (!dong->coders_queue_edf)
    {
        
    }
    
    insert_in_queue_edf(dong, code);
    
    while (dong->coders_queue_edf->coder_id != code->id)
    {
        pthread_cond_wait(&dong->cond_var, &dong->mutex_lock);
    }
    
    if (get_stop(code->prog))
    {
        pthread_mutex_unlock(&dong->mutex_lock);
        return (1);
    }
    print("has take a dongle", code);
    code->dongles_owned++;
    pthread_mutex_unlock(&dong->mutex_lock);
    return (0);
}

int give_back_dongle_edf(coder *code, dongle *dong)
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

void *edf(void *arg)
{
    coder *code;

    code = (coder *)arg;
    while(get_stop(code->prog) == 0)
    {
        if (take_dongle_edf(code, code->dongle_l) == -1)
            return (NULL);
        if (take_dongle_edf(code, code->dongle_r) == -1)
        {
            give_back_dongle_edf(code, code->dongle_l);
            return (NULL);
        }
        if (routine(code) == 0)
        {
            stop_prog(code->prog);
            return (0);
        }
    }
    return (NULL);
}
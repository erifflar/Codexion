/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   edf.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 15:01:07 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/17 11:16:09 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

long get_deadline(coder *code)
{
    long last_compile;
    
    last_compile = (code->last_compiled_time.tv_sec * 1000000 
                           + code->last_compiled_time.tv_usec);
    
    return (last_compile + (code->prog->time_to_burnout * 1000));
}

int insert_in_queue_edf(dongle *dong, coder *code)
{
    queue *new_queue;
    queue *temp;
    long deadline;
    
    new_queue = malloc(sizeof(queue));
    deadline = get_deadline(code);
    if (!new_queue)
        return (-1);
    
    new_queue->coder_id = code->id;
    new_queue->deadline = deadline;
    new_queue->next = NULL;

    if (!dong->coders_queue_edf || dong->coders_queue_edf->deadline > deadline)
    {
        new_queue->next = dong->coders_queue_edf;
        dong->coders_queue_edf = new_queue;
    }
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

int take_dongle_edf(coder *code, dongle *dong)
{
    while (!check_dongle_cooldown(dong))
    {
        usleep(100);
        if (get_stop(code->prog))
            return (1);
    }
    pthread_mutex_lock(&dong->mutex_lock);
    if (insert_in_queue_edf(dong, code) == -1)
    {
        pthread_mutex_unlock(&dong->mutex_lock);
        return (-1);
    }
    while (dong->coders_queue_edf->coder_id != code->id)
    {
        pthread_cond_wait(&dong->cond_var, &dong->mutex_lock);
    }
    
    if (get_stop(code->prog))
    {
        pthread_mutex_unlock(&dong->mutex_lock);
        return (1);
    }
    print("has taken a dongle", code);
    code->dongles_owned++;
    pthread_mutex_unlock(&dong->mutex_lock);
    return (0);
}

int give_back_dongle_edf(coder *code, dongle *dong)
{
    queue *temp;
    pthread_mutex_lock(&dong->mutex_lock);
    
    if (dong->coders_queue_edf && dong->coders_queue_edf->coder_id == code->id)
    {
        temp = dong->coders_queue_edf;
        dong->coders_queue_edf = dong->coders_queue_edf->next;
        free(temp);
    }
    gettimeofday(&dong->last_used_time, NULL);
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
        if (routine_edf(code) == 0)
        {
            stop_prog(code->prog);
            return (0);
        }
    }
    return (NULL);
}
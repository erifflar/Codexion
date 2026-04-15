/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitoring.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/28 16:43:23 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/15 15:55:50 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int validate_compiling(coder *cod, program *prog)
{
    int i;
    int j;
    int validate;
    
    j = prog->number_of_coders;
    i = 0;
    validate = 0;
    while(i < j)
    {
        if ((cod[i].compiled >= prog->number_of_compiles_required) && (cod[i].debugging >= prog->number_of_compiles_required) && (cod[i].refactoring >= prog->number_of_compiles_required))
            validate++;
        i++;
    }
    if (validate == prog->number_of_coders)
        return (1);
    return (0);
}

void *monitoring(void *arg)
{
    program *prog;
    struct timeval now;
    long time;
    int i;

    prog = (program *)arg;
    i = 0;
    while(prog->stop == 0)
    {
        pthread_mutex_lock(&prog->stop_mutex);
        if (prog->stop)
        {
            pthread_mutex_unlock(&prog->stop_mutex);
            return (NULL);
        }
        pthread_mutex_unlock(&prog->stop_mutex);
        i = 0;
        while (i < prog->number_of_coders)
        {
            gettimeofday(&now, NULL);
            time = (now.tv_sec - prog->coders[i].last_compiled_time.tv_sec) * 1000 + (now.tv_usec- prog->coders[i].last_compiled_time.tv_usec) / 1000;
            if (time > prog->time_to_burnout)
            {
                stop_prog(prog);
                print("has burnout", &prog->coders[i]);
                return (NULL);
            }
            i++;
        }
        if (validate_compiling(prog->coders, prog))
        {
            stop_prog(prog);
            return (NULL);
        }
    }
    return (NULL);
}

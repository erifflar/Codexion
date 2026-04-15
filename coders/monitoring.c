/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitoring.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/28 16:43:23 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/15 09:48:33 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int validate_compiling(coder *cod, program *prog)
{
    int i;
    int j;
    int validate;
    
    j = prog->numbers_of_coders;
    i = 0;
    validate = 0;
    while(i < j)
    {
        if (cod[i].compiled >= prog->number_of_compiles_required)
            validate++;
        i++;
    }
    if (validate == prog->numbers_of_coders)
        return (1);
    return (0);
}

void *monitoring(void *arg)
{
    program *prog;
    struct timeval now;
    long time;

    printf("AAAAAAAAAAAAAAAAA\n");
    prog = (program *)arg;
    while(1)
    {
        gettimeofday(&now, NULL);
        time = (now.tv_sec- prog->start_time.tv_sec) * 1000 + (now.tv_sec- prog->start_time.tv_sec) / 1000;
        fprintf(stderr, "%ld/%d\n", time, prog->time_to_burnout);
        fflush(stdout);
        if (time >= prog->time_to_burnout)
        {
            stop_prog(prog->coders);
            return (NULL);
        }
        if (validate_compiling(prog->coders, prog))
        {
            stop_prog(prog->coders);
            return (NULL);
        }
    }
    return (NULL);
}

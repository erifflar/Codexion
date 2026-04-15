/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_thread.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 15:28:14 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/15 15:25:23 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

void    init_threads(program *prog)
{
    int i;

    i = 0;
    // pthread_create(&codexion->main, NULL, monitoring, &codexion);
    while (i != prog->number_of_coders)
    {
        pthread_create(&prog->coders[i].thread_of_the_coding_man, NULL, choose_scheduler, &prog->coders[i]);
        usleep(100);
        i++;
    }
}

void    join_threads(program *prog)
{
    int i;

    i = -1;
    pthread_join(prog->main_thread, NULL);
    while (++i != prog->number_of_coders)
    {
        pthread_join(prog->coders[i].thread_of_the_coding_man, NULL);
    }
}
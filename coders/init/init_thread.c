/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_thread.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 15:28:14 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/15 09:43:58 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

void init_thread(program *codexion)
{
    int i;

    i = 0;
    // pthread_create(&codexion->main, NULL, monitoring, &codexion);
    while (i != codexion->numbers_of_coders)
    {
        pthread_create(&codexion->coders[i].thread_of_the_coding_man, NULL, choose_scheduler, &codexion->coders[i]);
        usleep(100);
        i++;
    }
}

void    join_thread(program *codexion)
{
    int i;

    i = -1;
    pthread_join(codexion->main, NULL);
    while (++i != codexion->numbers_of_coders)
    {
        pthread_join(codexion->coders[i].thread_of_the_coding_man, NULL);
    }
}
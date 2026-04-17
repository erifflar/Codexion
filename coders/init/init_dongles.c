/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_dongles.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 10:44:35 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/17 10:21:43 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

dongle  *init_dongles(program *prog)
{
    dongle *dong;
    int i;
    
    i = 0;
    dong = malloc(sizeof(dongle) * prog->number_of_coders);
    if (!dong)
        return (NULL);
    while(i < prog->number_of_coders)
    {
        dong[i].id = i + 1;
        dong[i].cooldown = prog->dongle_cooldown;
        dong[i].coders_queue = NULL;
        dong[i].coders_queue_edf = NULL;
        dong[i].queue_size = 0;
        pthread_mutex_init(&dong[i].mutex_lock, NULL);
        pthread_cond_init(&dong[i].cond_var, NULL);
        i++;
    }
    return (dong);
}



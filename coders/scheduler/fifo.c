/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fifo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 15:01:07 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/02 17:12:42 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

void *take_dongle(coder *coders, dongle *dongles)
{
    if (!dongles->coders_queue)
    {
        dongles->coders_queue = malloc(sizeof(int) * 2);
        dongles->coders_queue[0] = coders->id;
        dongles->coders_queue[1] = -1;
        coders->dongles_owned++;
    }
    else if (dongles->coders_queue[0] == coders->id)
    {
        coders->dongles_owned++;
        if (dongles->coders_queue[1] == -1)
            dongles->coders_queue[0] = -1;
        else
            dongles->coders_queue[0] = dongles->coders_queue[1];
    }
    else if (dongles->coders_queue[0] != coders->id)
    {
        if (dongles->coders_queue[1] == -1)
            dongles->coders_queue[0] = coders->id;
    }
    return (NULL);
}

void *fifo(void *arg)
{
    coder *code;

    code = (coder *)arg;
    fprintf(stderr, "\nFIFO: PROGRAM IS CURRENTLY ACTIVE\n");
    take_dongle(code, code->dongle_l);
    fprintf(stderr, "\nFIFO: PROGRAM IS CURRENTLY ACTIVE\n");
    take_dongle(code, code->dongle_r);
    fprintf(stderr, "\nFIFO: PROGRAM IS CURRENTLY ACTIVE\n");
    return (NULL);
}
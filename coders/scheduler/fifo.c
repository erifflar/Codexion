/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fifo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 15:01:07 by erifflar          #+#    #+#             */
/*   Updated: 2026/03/31 15:41:06 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

void *take_dongle(coder *coders, program *codexion, dongle *dongles)
{
    int i;
    int nbr_cod;
    int left;
    int right;
    
    left = 0;
    right = 0;
    nbr_cod = codexion->numbers_of_coders;
    i = 0;
    while(i < codexion->numbers_of_coders)
    {
        left = (i - 1 + nbr_cod) % nbr_cod;
        right = (i + 1) % nbr_cod;
        if (&coders[left] && coders[left].dongles_owned == 0)
        {
            coders[i].dongles_owned++;
            dongles->dongles--;
        }
        if (&coders[right] && coders[right].dongles_owned == 0)
        {
            coders[i].dongles_owned++;
            dongles->dongles--;
        }
        i++;
    }
}

void *fifo(void *arg)
{
    coder *corders;
    
    return (NULL);
}
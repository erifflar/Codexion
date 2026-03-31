/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chooser.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/31 10:52:03 by erifflar          #+#    #+#             */
/*   Updated: 2026/03/31 12:19:35 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

void *(*choose_scheduler(char *scheduler))(void *)
{
    if (strcmp(scheduler, "fifo") == 0)
    {
        return (fifo);
    }
    else if (strcmp(scheduler, "edf") == 0)
    {
        return (edf);
    }
    return (NULL);
}
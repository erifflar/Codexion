/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chooser.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/31 10:52:03 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/17 09:20:33 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

void *choose_scheduler(void *arg)
{
    coder *code;

    code = (coder *)arg;
    if (strcmp(code->prog->algo, "fifo") == 0)
    {
        return (fifo(arg));
    }
    else if (strcmp(code->prog->algo, "edf") == 0)
    {
        return (edf(arg));
    }
    return (NULL);
}
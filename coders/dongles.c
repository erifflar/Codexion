/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 10:44:35 by erifflar          #+#    #+#             */
/*   Updated: 2026/03/27 14:48:59 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

dongle *init_dongle(program *prog)
{
    dongle *dong;
    
    dong = malloc(sizeof(dongle));
    if (!dong)
        return (NULL);
    dong->dongles = prog->numbers_of_coders;
    dong->cooldown = prog->dongle_cooldown;
    return (dong);
}



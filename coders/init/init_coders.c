/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_coders.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/28 15:59:14 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/15 15:49:41 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

coder *init_coders(program *prog, dongle *dongles)
{
    coder *result;
    int i;

    result = malloc(sizeof(coder) * (prog->number_of_coders + 1));
    if (!result)
        return (NULL);
    i = 0;
    while (i < prog->number_of_coders)
    {
        result[i].prog = prog;
        result[i].id = i + 1;
        result[i].dongles_owned = 0;
        result[i].compiled = 0;
        result[i].debugging = 0;
        result[i].refactoring = 0;
        result[i].burn_out = 0;
        result[i].dongle_l = &dongles[i];
        if (i == prog->number_of_coders - 1)
            result[i].dongle_r = &dongles[0];
        else
            result[i].dongle_r = &dongles[i + 1];
        i++;
        gettimeofday(&result[i].last_compiled_time, NULL);
    }
    return (result);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_coders.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/28 15:59:14 by erifflar          #+#    #+#             */
/*   Updated: 2026/03/31 10:31:32 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

coder *init_coders(program *prog)
{
    coder *result;
    int i;

    result = malloc(sizeof(coder) * prog->numbers_of_coders + 1);
    if (!result)
        return (NULL);
    i = 0;
    while (i < prog->numbers_of_coders)
    {
        result[i].id = i;
        result[i].dongles_owned = 0;
        result[i].compiled = 0;
        result[i].debuging = 0;
        result[i].refactoring = 0;
        result[i].burn_out = 0;
        i++;
    }
    return (result);
}
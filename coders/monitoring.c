/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitoring.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/28 16:43:23 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/13 11:37:06 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int validate_compiling(coder *cod, program *prog)
{
    int i;
    int j;
    int validate;
    
    j = prog->numbers_of_coders;
    i = 0;
    validate = 0;
    while(i < j)
    {
        if (cod[i].compiled >= prog->number_of_compiles_required)
            validate++;
        i++;
    }
    if (validate == prog->numbers_of_coders)
        return (1);
    return (0);
}

int monitoring(program *prog, coder *cod)
{
    int i;
    int j;
    int validate;
    
    j = prog->numbers_of_coders;
    i = 0;
    validate = 0;
    if (validate_compiling(prog->coders, prog))
    {
        return (1);
    }
    while(i < j)
    {
        if (cod[i].burn_out > 0)
        {
            printf("%d has burn out\n", cod[i].id);
            fflush(stdout);
            return(1);
        }
        i++;
    }
    return (0);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 10:44:43 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/13 09:29:26 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int main(int argc, char **argv)
{
    int i;
    program *main_prog;

    i = 0;
    if (argc != 9)
    {
        printf("Error");
        return (0);
    }
    if (parse_int(argv))
    {
        main_prog = fill_program(argv);
        if (!main_prog) {
            fprintf(stderr, "Error: allocation failed\n");
            return (1);
        }
        init_thread(main_prog);
        printf("BUG");
        if (monitoring(main_prog, main_prog->coders))
        {
            printf("PROGRAM HAS STOP");
            return (0);
        }
        // int j = 0;
        // while(j < 10000)
        // {
        //     printf("-----CODER NUMBER %d-----\n", cod[j].id);
        //     printf("id: %d\n", cod[j].id);
        //     printf("dongles: %d\n", cod[j].dongles_owned);
        //     printf("compiling: %d\n", cod[j].compiled);
        //     printf("debuging: %d\n", cod[j].debuging);
        //     printf("refactoring: %d\n", cod[j].refactoring);
        //     printf("burn_out: %d\n\n", cod[j].burn_out);
        //     j++;
        // }
        join_thread(main_prog);
        return (0);
    }
}
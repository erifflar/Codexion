/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 10:44:43 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/17 16:04:43 by erifflar         ###   ########.fr       */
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
        init_threads(main_prog);
        join_threads(main_prog);
        pthread_mutex_destroy(&main_prog->stop_mutex);
        free(main_prog->coders);
        free(main_prog);
        return (0);
    }
}
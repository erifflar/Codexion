/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_program.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 11:25:40 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/15 15:43:37 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

program *fill_program(char **argv)
{
    program *prog;
    dongle *dongles;

    prog = malloc(sizeof(program));
    if (!prog)
        return (NULL);

    prog->number_of_coders = atoi(argv[1]);
    prog->time_to_burnout = atoi(argv[2]);
    prog->time_to_compile = atoi(argv[3]);
    prog->time_to_debug = atoi(argv[4]);
    prog->time_to_refactor = atoi(argv[5]);
    prog->number_of_compiles_required = atoi(argv[6]);
    prog->dongle_cooldown = atoi(argv[7]);
    prog->algo = argv[8];
    dongles = init_dongles(prog);
    prog->coders = init_coders(prog, dongles);
    prog->stop = 0;
    pthread_mutex_init(&prog->stop_mutex, NULL);
    pthread_create(&prog->main_thread, NULL, monitoring, prog);
    gettimeofday(&prog->start_time, NULL);
    return (prog);
}
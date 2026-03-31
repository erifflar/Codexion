/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 10:44:31 by erifflar          #+#    #+#             */
/*   Updated: 2026/03/31 15:55:30 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */





#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct dongles
{
    int dongles;
    int cooldown;
} dongle;

typedef struct coders
{
    pthread_t thread_of_the_coding_man;
    int id;
    int dongles_owned;
    int compiled;
    int debuging;
    int refactoring;
    int burn_out;
} coder;

typedef struct codexion
{
    coder *coders;
    int numbers_of_coders;
    int time_to_burnout;
    int time_to_compile;
    int time_to_debug;
    int time_to_refactor;
    int number_of_compiles_required;
    int dongle_cooldown;
    char *algo;
} program;

int	ft_isdigit(int c);
int parse_int(char **argv);
program *fill_program(char **argv);
dongle *init_dongle(program *prog);
coder *init_coders(program *prog);
int validate_compiling(coder *cod, program *prog);
int monitoring(program *prog, coder *cod);
void init_thread(program *codexion);
void    join_thread(program *codexion);
void *(*choose_scheduler(char *scheduler))(void *);
void *fifo(void *arg);
void *edf(void *arg);

#endif
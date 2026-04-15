/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 10:44:31 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/15 09:34:25 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>

typedef struct codexion program;



typedef struct dongles
{
    int id;
    int cooldown;
    int *coders_queue;
    int queue_size;
    int queue_capacity;
    pthread_mutex_t mutex_lock;
    pthread_cond_t  cond_var;
} dongle;

typedef struct coders
{
    program *prog;
    pthread_t thread_of_the_coding_man;
    int id;
    int dongles_owned;
    int compiled;
    int debuging;
    int refactoring;
    int burn_out;
    int state;
    dongle *dongle_l;
    dongle *dongle_r;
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
    int stop;
    struct timeval start_time;
    pthread_t main;
    pthread_mutex_t stop_mutex;
} program;

int	ft_isdigit(int c);
int parse_int(char **argv);
program *fill_program(char **argv);
dongle *init_dongle(program *prog);
coder *init_coders(program *prog, dongle *dongles);
int validate_compiling(coder *cod, program *prog);
void *monitoring(void *arg);
void init_thread(program *codexion);
void    join_thread(program *codexion);
void *choose_scheduler(void *arg);
void *fifo(void *arg);
void *edf(void *arg);
int routine(coder *code);
int give_back_dongle(coder *code, dongle *dong);
int print(char *message, coder *code);
int stop_prog(coder *code);

#endif
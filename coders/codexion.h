/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 10:44:31 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/17 16:04:30 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <sys/time.h>

typedef struct s_program program;

typedef struct s_queue
{
    int                 coder_id;
    long                deadline;
    struct s_queue *next;
}   queue;

typedef struct s_dongle
{
    int                 id;
    long long           cooldown;
    int                 *coders_queue;
    queue               *coders_queue_edf; 
    int                 queue_size;
    int                 queue_capacity;
    pthread_mutex_t     mutex_lock;
    pthread_cond_t      cond_var;
    struct timeval      last_used_time;
}   dongle;

typedef struct s_coder
{
    program            *prog;
    pthread_t          thread_of_the_coding_man;
    struct timeval     last_compiled_time;
    int                id;
    int                dongles_owned;
    int                compiled;
    int                debugging;
    int                refactoring;
    int                burn_out;
    dongle             *dongle_l;
    dongle             *dongle_r;
}   coder;

struct s_program
{
    coder              *coders;
    int                number_of_coders;
    int                time_to_burnout;
    int                time_to_compile;
    int                time_to_debug;
    int                time_to_refactor;
    int                number_of_compiles_required;
    int                dongle_cooldown;
    char               *algo;
    int                stop;
    struct timeval     start_time;
    pthread_t          main_thread;
    pthread_mutex_t    stop_mutex;
};

int     ft_isdigit(int c);
int     parse_int(char **argv);
program *fill_program(char **argv);
dongle  *init_dongles(program *prog);
coder   *init_coders(program *prog, dongle *dongles);
int     validate_compiling(coder *cod, program *prog);
void    *monitoring(void *arg);
void    init_threads(program *prog);
void    join_threads(program *prog);
void    *choose_scheduler(void *arg);
void    *fifo(void *arg);
void    *edf(void *arg);
int     routine_fifo(coder *code);
int     routine_edf(coder *code);
int     take_dongle_fifo(coder *code, dongle *dong);
int     give_back_dongle_fifo(coder *code, dongle *dong);
int     take_dongle_edf(coder *code, dongle *dong);
int     give_back_dongle_edf(coder *code, dongle *dong);
int     print(char *message, coder *code);
int     stop_prog(program *prog);
int     check_dongle_cooldown(dongle *dongle);
int     get_stop(program *prog);
int     get_time_simulation(program *prog);


#endif
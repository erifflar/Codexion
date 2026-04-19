/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 10:44:31 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/19 14:00:06 by erifflar         ###   ########.fr       */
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

typedef struct s_program	t_program;

typedef struct s_queue
{
	int				coder_id;
	long			deadline;
	struct s_queue	*next;
}	t_queue;

typedef struct s_dongle
{
	int				id;
	long long		cooldown;
	int				*coders_queue;
	t_queue			*coders_queue_edf;
	int				queue_size;
	int				queue_capacity;
	pthread_mutex_t	mutex_lock;
	pthread_cond_t	cond_var;
	struct timeval	last_used_time;
}	t_dongle;

typedef struct s_coder
{
	t_program		*prog;
	pthread_t		thread_of_the_coding_man;
	struct timeval	last_compiled_time;
	int				id;
	int				dongles_owned;
	int				compiled;
	int				debugging;
	int				refactoring;
	int				burn_out;
	t_dongle		*dongle_l;
	t_dongle		*dongle_r;
}	t_coder;

struct s_program
{
	t_coder			*coders;
	t_dongle		*dongles;
	int				number_of_coders;
	int				time_to_burnout;
	int				time_to_compile;
	int				time_to_debug;
	int				time_to_refactor;
	int				number_of_compiles_required;
	int				dongle_cooldown;
	char			*algo;
	int				stop;
	struct timeval	start_time;
	pthread_t		main_thread;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	print_mutex;
};

int			ft_isdigit(int c);
int			parse_int(char **argv);
t_program	*fill_program(char **argv);
t_dongle	*init_dongles(t_program *prog);
t_coder		*init_coders(t_program *prog, t_dongle *dongles);
int			validate_compiling(t_coder *cod, t_program *prog);
void		*monitoring(void *arg);
int			check_burnout(t_program *prog);
long		get_time_diff(t_program *prog, int i, struct timeval now);
void		init_threads(t_program *prog);
void		join_threads(t_program *prog);
void		*choose_scheduler(void *arg);
void		*fifo(void *arg);
void		*edf(void *arg);
int			routine_fifo(t_coder *code);
int			routine_edf(t_coder *code);
int			init_fifo_queue(t_dongle *dong, t_coder *code);
int			wait_fifo_turn(t_dongle *dong, t_coder *code);
int			take_dongle_fifo(t_coder *code, t_dongle *dong);
int			give_back_dongle_fifo(t_coder *code, t_dongle *dong);
int			take_dongle_edf(t_coder *code, t_dongle *dong);
int			give_back_dongle_edf(t_coder *code, t_dongle *dong);
int			check_dongle_cooldown(t_dongle *dongle);
int			print(char *message, t_coder *code);
int			stop_prog(t_program *prog);
int			get_stop(t_program *prog);
int			get_time_simulation(t_program *prog);
long		get_deadline(t_coder *code);
int			handle_cooldown(t_dongle *dong, t_coder *code);
int			handle_edf_cooldown(t_dongle *dong, t_coder *code);
void		*one_coder_fifo(t_coder *code);
void		*one_coder_edf(t_coder *code);
void		better_usleep(long long ms, t_program *prog);

#endif
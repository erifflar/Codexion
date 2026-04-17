/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 12:03:10 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/17 09:32:38 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int	ft_isdigit(int c)
{
	if (c >= 48 && c <= 57)
		return (1);
	return (0);
}

int print(char *message, coder *code)
{
	struct timeval now;
	long time;

	gettimeofday(&now, NULL);
	time = (now.tv_sec - code->prog->start_time.tv_sec) * 1000 + (now.tv_usec - code->prog->start_time.tv_usec) / 1000;
	printf("%ld %d %s\n", time, code->id, message);
	fflush(stdout);
	return (1);
}


int stop_prog(program *prog)
{
	pthread_mutex_lock(&prog->stop_mutex);
	prog->stop = 1;
	pthread_mutex_unlock(&prog->stop_mutex);
	return (1);
}

int get_stop(program *prog)
{
    int stop;

    pthread_mutex_lock(&prog->stop_mutex);
    stop = prog->stop;
    pthread_mutex_unlock(&prog->stop_mutex);
    return (stop);
}

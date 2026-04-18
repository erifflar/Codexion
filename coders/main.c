/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erifflar <erifflar@student.42lehavre.fr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 10:44:43 by erifflar          #+#    #+#             */
/*   Updated: 2026/04/18 15:50:03 by erifflar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	free_simulation(t_program *prog)
{
	int		i;
	t_queue	*tmp;

	i = 0;
	while (i < prog->number_of_coders)
	{
		pthread_mutex_destroy(&prog->dongles[i].mutex_lock);
		pthread_cond_destroy(&prog->dongles[i].cond_var);
		if (prog->dongles[i].coders_queue)
			free(prog->dongles[i].coders_queue);
		while (prog->dongles[i].coders_queue_edf)
		{
			tmp = prog->dongles[i].coders_queue_edf;
			prog->dongles[i].coders_queue_edf = tmp->next;
			free(tmp);
		}
		i++;
	}
	free(prog->dongles);
	free(prog->coders);
	pthread_mutex_destroy(&prog->stop_mutex);
	free(prog);
}

int	main(int argc, char **argv)
{
	int			i;
	t_program	*main_prog;

	i = 0;
	if (argc != 9)
	{
		printf("Error too many argument or less than 8\n");
		return (0);
	}
	if (parse_int(argv))
	{
		main_prog = fill_program(argv);
		if (!main_prog)
		{
			fprintf(stderr, "Error: allocation failed\n");
			return (1);
		}
		init_threads(main_prog);
		join_threads(main_prog);
		free_simulation(main_prog);
		return (0);
	}
}

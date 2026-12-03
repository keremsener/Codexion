/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ksener <ksener@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:49:05 by ksener            #+#    #+#             */
/*   Updated: 2026/12/02 11:49:06 by ksener           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdlib.h>

static int	init_dongles(t_sim *sim)
{
	int	i;

	sim->dongles = malloc(sizeof(t_dongle) * sim->num_coders);
	if (!sim->dongles)
		return (-1);
	i = 0;
	while (i < sim->num_coders)
	{
		sim->dongles[i].is_taken = 0;
		sim->dongles[i].available_at = 0;
		sim->dongles[i].heap_size = 0;
		sim->dongles[i].heap = malloc(sizeof(t_node) * sim->num_coders);
		if (!sim->dongles[i].heap)
			return (-1);
		pthread_mutex_init(&sim->dongles[i].mutex, NULL);
		pthread_cond_init(&sim->dongles[i].cond, NULL);
		i++;
	}
	return (0);
}

static int	init_coders(t_sim *sim)
{
	int	i;

	sim->coders = malloc(sizeof(t_coder) * sim->num_coders);
	if (!sim->coders)
		return (-1);
	i = 0;
	while (i < sim->num_coders)
	{
		sim->coders[i].id = i + 1;
		sim->coders[i].compile_count = 0;
		sim->coders[i].last_compile = sim->start_time;
		sim->coders[i].left = &sim->dongles[i];
		sim->coders[i].right = &sim->dongles[(i + 1) % sim->num_coders];
		sim->coders[i].sim = sim;
		i++;
	}
	return (0);
}

int	init_sim(t_sim *sim)
{
	sim->is_over = 0;
	sim->next_request_id = 0;
	sim->dongles = NULL;
	sim->coders = NULL;
	sim->start_time = get_time_ms();
	if (pthread_mutex_init(&sim->sim_mutex, NULL) != 0)
		return (-1);
	if (pthread_mutex_init(&sim->print_mutex, NULL) != 0)
		return (-1);
	if (init_dongles(sim) == -1)
		return (-1);
	if (init_coders(sim) == -1)
		return (-1);
	return (0);
}

void	cleanup_sim(t_sim *sim)
{
	int	i;

	if (sim->dongles)
	{
		i = 0;
		while (i < sim->num_coders)
		{
			pthread_mutex_destroy(&sim->dongles[i].mutex);
			pthread_cond_destroy(&sim->dongles[i].cond);
			free(sim->dongles[i].heap);
			i++;
		}
		free(sim->dongles);
	}
	if (sim->coders)
		free(sim->coders);
	pthread_mutex_destroy(&sim->sim_mutex);
	pthread_mutex_destroy(&sim->print_mutex);
}

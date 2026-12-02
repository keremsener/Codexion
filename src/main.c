/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ksener <ksener@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:53:20 by ksener            #+#    #+#             */
/*   Updated: 2026/12/02 12:04:02 by ksener           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	join_all(t_sim *sim, pthread_t monitor, int count, int has_mon)
{
	int	i;

	if (has_mon)
		pthread_join(monitor, NULL);
	i = 0;
	while (i < count)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
}

static void	stop_simulation(t_sim *sim)
{
	pthread_mutex_lock(&sim->sim_mutex);
	sim->is_over = 1;
	pthread_mutex_unlock(&sim->sim_mutex);
}

static int	start_coders(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->num_coders)
	{
		if (pthread_create(&sim->coders[i].thread, NULL,
				coder_routine, &sim->coders[i]) != 0)
		{
			stop_simulation(sim);
			join_all(sim, 0, i, 0);
			return (-1);
		}
		i++;
	}
	return (0);
}

static int	run_simulation(t_sim *sim)
{
	pthread_t	monitor;

	monitor = 0;
	if (start_coders(sim) == -1)
		return (-1);
	if (pthread_create(&monitor, NULL, monitor_routine, sim) != 0)
	{
		stop_simulation(sim);
		join_all(sim, monitor, sim->num_coders, 0);
		return (-1);
	}
	join_all(sim, monitor, sim->num_coders, 1);
	return (0);
}

int	main(int argc, char **argv)
{
	t_sim	sim;

	if (parse_args(argc, argv, &sim) == -1)
		return (1);
	if (init_sim(&sim) == -1)
	{
		cleanup_sim(&sim);
		return (1);
	}
	if (run_simulation(&sim) == -1)
	{
		cleanup_sim(&sim);
		return (1);
	}
	cleanup_sim(&sim);
	return (0);
}

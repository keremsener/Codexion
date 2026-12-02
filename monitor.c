/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ksener <ksener@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:30:48 by ksener            #+#    #+#             */
/*   Updated: 2026/11/30 14:45:00 by ksener           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <unistd.h>

static void	wake_all_dongles(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->num_coders)
	{
		pthread_mutex_lock(&sim->dongles[i].mutex);
		pthread_cond_broadcast(&sim->dongles[i].cond);
		pthread_mutex_unlock(&sim->dongles[i].mutex);
		i++;
	}
}

static int	check_coder_status(t_sim *sim, int i, int *finished)
{
	int	done;

	pthread_mutex_lock(&sim->sim_mutex);
	done = (sim->must_compile > 0
			&& sim->coders[i].compile_count >= sim->must_compile);
	if (done)
		(*finished)++;
	if (!done && (get_time_ms() - sim->coders[i].last_compile)
		>= sim->burnout_time)
	{
		sim->is_over = 1;
		pthread_mutex_unlock(&sim->sim_mutex);
		print_status(sim, sim->coders[i].id, "burned out", 1);
		wake_all_dongles(sim);
		return (1);
	}
	pthread_mutex_unlock(&sim->sim_mutex);
	return (0);
}

static int	check_all_finished(t_sim *sim, int finished)
{
	if (sim->must_compile > 0 && finished == sim->num_coders)
	{
		pthread_mutex_lock(&sim->sim_mutex);
		sim->is_over = 1;
		pthread_mutex_unlock(&sim->sim_mutex);
		wake_all_dongles(sim);
		return (1);
	}
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;
	int		i;
	int		finished;

	sim = (t_sim *)arg;
	while (1)
	{
		finished = 0;
		i = 0;
		while (i < sim->num_coders)
		{
			if (check_coder_status(sim, i, &finished))
				return (NULL);
			i++;
		}
		if (check_all_finished(sim, finished))
			return (NULL);
		usleep(500);
	}
	// return (NULL);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ksener <ksener@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 13:32:49 by ksener            #+#    #+#             */
/*   Updated: 2026/11/30 14:28:41 by ksener           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <unistd.h>

static int	compile_step(t_coder *coder, t_sim *sim)
{
	int	done;

	pthread_mutex_lock(&sim->sim_mutex);
	coder->last_compile = get_time_ms();
	coder->compile_count++;
	done = (sim->must_compile > 0 && coder->compile_count >= sim->must_compile);
	pthread_mutex_unlock(&sim->sim_mutex);
	print_status(sim, coder->id, "is compiling", 0);
	smart_sleep(sim->compile_time, sim);
	release_dongles(coder);
	return (done);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;
	t_sim	*sim;

	coder = (t_coder *)arg;
	sim = coder->sim;
	if (coder->id % 2 == 0)
		usleep(1000);
	while (!is_sim_over(sim))
	{
		if (!take_dongles(coder))
			break ;
		if (compile_step(coder, sim))
			break ;
		print_status(sim, coder->id, "is debugging", 0);
		smart_sleep(sim->debug_time, sim);
		print_status(sim, coder->id, "is refactoring", 0);
		smart_sleep(sim->refactor_time, sim);
	}
	return (NULL);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ksener <ksener@student.42kocaeli.com.tr>   #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-02 09:44:20 by ksener            #+#    #+#             */
/*   Updated: 2026-12-02 09:44:20 by ksener           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"
#include <unistd.h>

static long	priority_calculate(t_sim *sim, t_coder *coder)
{
	long	value;

	if (sim->is_edf == 1)
	{
		pthread_mutex_lock(&sim->sim_mutex);
		value = coder->last_compile + sim->burnout_time;
		pthread_mutex_unlock(&sim->sim_mutex);
		return (value);
	}
	return (get_time_ms());
}

static int	take_one_dongle(t_dongle *dongle, t_coder *coder)
{
	pthread_mutex_lock(&dongle->mutex);
	heap_push(dongle, coder->id, priority_calculate(coder->sim, coder));
	wait_for_dongle(dongle, coder);
	if (is_sim_over(coder->sim))
	{
		pthread_mutex_unlock(&dongle->mutex);
		return (0);
	}
	heap_pop(dongle);
	dongle->is_taken = 1;
	pthread_mutex_unlock(&dongle->mutex);
	print_status(coder->sim, coder->id, "has taken a dongle", 0);
	return (1);
}

static int	handle_single_coder(t_coder *coder, t_dongle *first)
{
	if (!take_one_dongle(first, coder))
		return (0);
	while (!is_sim_over(coder->sim))
		usleep(500);
	release_one_dongle(first, coder->sim);
	return (0);
}

int	take_dongles(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;

	first = coder->left;
	second = coder->right;
	if (coder->right < coder->left)
	{
		first = coder->right;
		second = coder->left;
	}
	if (coder->sim->num_coders == 1)
		return (handle_single_coder(coder, first));
	if (!take_one_dongle(first, coder))
		return (0);
	if (!take_one_dongle(second, coder))
	{
		release_one_dongle(first, coder->sim);
		return (0);
	}
	return (1);
}

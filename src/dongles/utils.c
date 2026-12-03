/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ksener <ksener@student.42kocaeli.com.tr>   #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-02 09:44:01 by ksener            #+#    #+#             */
/*   Updated: 2026-12-02 09:44:01 by ksener           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

static struct timespec	ms_to_timespec(long ms)
{
	struct timespec	ts;

	ts.tv_sec = ms / 1000;
	ts.tv_nsec = (ms % 1000) * 1000000L;
	return (ts);
}

void	release_one_dongle(t_dongle *dongle, t_sim *sim)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->is_taken = 0;
	dongle->available_at = get_time_ms() + sim->cooldown;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->mutex);
}

void	wait_for_dongle(t_dongle *dongle, t_coder *coder)
{
	struct timespec	ts;

	while (!is_sim_over(coder->sim))
	{
		if (!dongle->is_taken && dongle->heap[0].coder_id == coder->id)
		{
			if (get_time_ms() >= dongle->available_at)
				break ;
			ts = ms_to_timespec(dongle->available_at);
			pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &ts);
		}
		else
			pthread_cond_wait(&dongle->cond, &dongle->mutex);
	}
}

int	take_one_dongle(t_dongle *dongle, t_coder *coder)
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

void	release_dongles(t_coder *coder)
{
	release_one_dongle(coder->left, coder->sim);
	release_one_dongle(coder->right, coder->sim);
}

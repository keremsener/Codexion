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

	pthread_mutex_lock(&sim->sim_mutex);
	if (sim->is_edf == 1)
		value = coder->last_compile + sim->burnout_time;
	else
		value = ++sim->next_request_id;
	pthread_mutex_unlock(&sim->sim_mutex);
	return (value);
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

static int	is_dongle_ready(t_dongle *dongle, t_coder *coder)
{
	return (!dongle->is_taken && dongle->heap_size > 0
		&& dongle->heap[0].coder_id == coder->id
		&& get_time_ms() >= dongle->available_at);
}

static int	take_pair(t_coder *coder, t_dongle *first, t_dongle *second)
{
	long	priority;

	priority = priority_calculate(coder->sim, coder);
	pthread_mutex_lock(&first->mutex);
	pthread_mutex_lock(&second->mutex);
	heap_push(first, coder->id, priority);
	heap_push(second, coder->id, priority);
	pthread_mutex_unlock(&second->mutex);
	pthread_mutex_unlock(&first->mutex);
	while (!is_sim_over(coder->sim))
	{
		pthread_mutex_lock(&first->mutex);
		pthread_mutex_lock(&second->mutex);
		if (is_sim_over(coder->sim))
		{
			pthread_mutex_unlock(&second->mutex);
			pthread_mutex_unlock(&first->mutex);
			return (0);
		}
		if (is_dongle_ready(first, coder) && is_dongle_ready(second, coder))
		{
			heap_pop(first);
			heap_pop(second);
			first->is_taken = 1;
			second->is_taken = 1;
			pthread_mutex_unlock(&second->mutex);
			pthread_mutex_unlock(&first->mutex);
			return (1);
		}
		pthread_mutex_unlock(&second->mutex);
		pthread_mutex_unlock(&first->mutex);
		usleep(500);
	}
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
	return (take_pair(coder, first, second));
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ksener <ksener@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 14:52:56 by ksener            #+#    #+#             */
/*   Updated: 2026/11/26 14:53:00 by ksener           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	is_higher(t_node a, t_node b)
{
	if (a.priority < b.priority)
		return (1);
	if (a.priority == b.priority)
	{
		if (a.coder_id < b.coder_id)
			return (1);
	}
	return (0);
}

static void	swap_nodes(t_node *a, t_node *b)
{
	t_node	temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

void	heap_push(t_dongle *dongle, int coder_id, long priority)
{
	int	i;
	int	parent;

	i = dongle->heap_size;
	dongle->heap[i].coder_id = coder_id;
	dongle->heap[i].priority = priority;
	dongle->heap_size++;
	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!is_higher(dongle->heap[i], dongle->heap[parent]))
			break ;
		swap_nodes(&dongle->heap[i], &dongle->heap[parent]);
		i = parent;
	}
}

static void	sift_down(t_dongle *dongle)
{
	int	i;
	int	smallest;
	int	left;
	int	right;

	i = 0;
	while (1)
	{
		smallest = i;
		left = 2 * i + 1;
		right = 2 * i + 2;
		if (left < dongle->heap_size
			&& is_higher(dongle->heap[left], dongle->heap[smallest]))
			smallest = left;
		if (right < dongle->heap_size
			&& is_higher(dongle->heap[right], dongle->heap[smallest]))
			smallest = right;
		if (smallest == i)
			break ;
		swap_nodes(&dongle->heap[i], &dongle->heap[smallest]);
		i = smallest;
	}
}

void	heap_pop(t_dongle *dongle)
{
	if (dongle->heap_size <= 0)
		return ;
	dongle->heap_size--;
	dongle->heap[0] = dongle->heap[dongle->heap_size];
	sift_down(dongle);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ksener <ksener@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 12:37:32 by ksener            #+#    #+#             */
/*   Updated: 2026/12/02 12:37:35 by ksener           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_sim	t_sim;

typedef struct s_node
{
	int		coder_id;
	long	priority;
}	t_node;

typedef struct s_dongle
{
	int				is_taken;
	long			available_at;
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	t_node			*heap;
	int				heap_size;
}	t_dongle;

typedef struct s_coder
{
	int			id;
	pthread_t	thread;
	int			compile_count;
	long		last_compile;
	t_dongle	*left;
	t_dongle	*right;
	t_sim		*sim;
}	t_coder;

struct s_sim
{
	int				num_coders;
	long			burnout_time;
	long			compile_time;
	long			debug_time;
	long			refactor_time;
	int				must_compile;
	long			cooldown;
	int				is_edf;
	long			start_time;
	int				is_over;
	pthread_mutex_t	sim_mutex;
	pthread_mutex_t	print_mutex;
	t_dongle		*dongles;
	t_coder			*coders;
};

int		ft_atoi(const char *str);
long	get_time_ms(void);
int		is_sim_over(t_sim *sim);
void	smart_sleep(long duration_ms, t_sim *sim);
void	print_status(t_sim *sim, int coder_id, char *status, int is_burnout);
void	heap_push(t_dongle *dongle, int coder_id, long priority);
void	heap_pop(t_dongle *dongle);
void	release_one_dongle(t_dongle *dongle, t_sim *sim);
void	wait_for_dongle(t_dongle *dongle, t_coder *coder);
int		take_dongles(t_coder *coder);
void	release_dongles(t_coder *coder);
void	*coder_routine(void *arg);
void	*monitor_routine(void *arg);
int		parse_args(int argc, char *argv[], t_sim *sim);
int		parse_args(int argc, char *argv[], t_sim *sim);
int		init_sim(t_sim *sim);
void	cleanup_sim(t_sim *sim);
#endif

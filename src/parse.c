/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ksener <ksener@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 13:21:17 by ksener            #+#    #+#             */
/*   Updated: 2026/12/02 11:46:00 by ksener           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdlib.h>

static int	is_valid_number(char *str)
{
	long	res;
	int		i;

	if (!str || !str[0])
		return (-1);
	i = 0;
	if (str[i] == '+')
		i++;
	if (!str[i])
		return (-1);
	res = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (-1);
		res = (res * 10) + (str[i] - '0');
		if (res > 2147483647)
			return (-1);
		i++;
	}
	return (0);
}

static int	scheduler_checker(char *str)
{
	char	*choice1;
	char	*choice2;
	int		i;

	choice1 = "fifo";
	choice2 = "edf";
	i = 0;
	while (str[i] && choice1[i] && str[i] == choice1[i])
		i++;
	if (str[i] == '\0' && choice1[i] == '\0')
		return (0);
	i = 0;
	while (str[i] && choice2[i] && str[i] == choice2[i])
		i++;
	if (str[i] == '\0' && choice2[i] == '\0')
		return (1);
	return (-1);
}

static int	check_all_args(char **argv)
{
	int	i;

	i = 1;
	while (i <= 7)
	{
		if (is_valid_number(argv[i]) == -1)
			return (-1);
		i++;
	}
	if (scheduler_checker(argv[8]) == -1)
		return (-1);
	return (0);
}

int	parse_args(int argc, char *argv[], t_sim *sim)
{
	if (argc != 9 || check_all_args(argv) == -1)
		return (-1);
	sim->num_coders = atoi(argv[1]);
	sim->burnout_time = atoi(argv[2]);
	sim->compile_time = atoi(argv[3]);
	sim->debug_time = atoi(argv[4]);
	sim->refactor_time = atoi(argv[5]);
	sim->must_compile = atoi(argv[6]);
	sim->cooldown = atoi(argv[7]);
	sim->is_edf = scheduler_checker(argv[8]);
	if (sim->num_coders <= 0 || sim->must_compile < 1
		|| sim->burnout_time <= 0 || sim->compile_time <= 0
		|| sim->debug_time <= 0 || sim->refactor_time <= 0
		|| sim->cooldown < 0)
		return (-1);
	return (0);
}

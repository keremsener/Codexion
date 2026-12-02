/* *********************************************************************** */
/*                                                                         */
/*                                                     :::      ::::::::   */
/* main.c                                            :+:      :+:    :+:   */
/*                                                 +:+ +:+         +:+     */
/* By: ksener <ksener@student.42kocaeli.com.tr   +#+  +:+       +#+        */
/*                                             +#+#+#+#+#+   +#+           */
/* Created: 2026/12/02 11:53:20 by ksener          #+#    #+#              */
/* Updated: 2026/12/02 12:03:19 by ksener          ###   ########.fr       */
/*                                                                         */
/* *********************************************************************** */

#include "codexion.h"

int main(int argc, char **argv)
{
    t_sim       sim;
    pthread_t   monitor;
    int         i;

    if (parse_args(argc, argv, &sim) == -1)
        return (1);
    
    if (init_sim(&sim) == -1)
    {
        cleanup_sim(&sim);
        return (1);
    }
    
    i = 0;
    while (i <= sim.num_coders)
    {
        pthread_create(&sim.coders[i].thread, NULL, coder_routine, &sim.coders[i]);
        pthread_create(&monitor, NULL, monitor_routine, &sim);
        i++;
    }
    pthread_join(monitor, NULL);
    i = 0;
    while (i <= sim.num_coders)
    {
        pthread_join(sim.coders[i].thread, NULL);
        i++;
    }
    cleanup_sim(&sim);
    return 0;
}
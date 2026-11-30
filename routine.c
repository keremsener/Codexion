/* *********************************************************************** */
/*                                                                         */
/*                                                     :::      ::::::::   */
/* routine.c                                         :+:      :+:    :+:   */
/*                                                 +:+ +:+         +:+     */
/* By: ksener <ksener@student.42kocaeli.com.tr   +#+  +:+       +#+        */
/*                                             +#+#+#+#+#+   +#+           */
/* Created: 2026/11/30 13:32:49 by ksener          #+#    #+#              */
/* Updated: 2026/11/30 14:17:08 by ksener          ###   ########.fr       */
/*                                                                         */
/* *********************************************************************** */

#include "codexion.h"

void *coder_routine(void *arg)
{
    t_coder *coder = (t_coder *)arg;
    t_sim *sim = coder->sim;

    if (coder->id % 2 == 0)
        usleep(1000);
    while (!is_sim_over(coder->sim))
    {
        if (!take_dongles(coder))
            break;
        sim->sim_mutex;
        coder->last_compile = get_time_ms();
        coder->compile_count++;
        print_status(coder->sim, coder->id, "is compiling", 0);
        smart_sleep(coder->sim->compile_time,coder->sim);
        release_dongles(coder);
        if (coder->sim->must_compile > 0)
        {
            if (coder->compile_count >= coder->sim->must_compile)
                break;
        }
        print_status(coder->sim, coder->id, "is debugging", 0);
        smart_sleep(coder->sim->debug_time, coder->sim);
        print_status(coder->sim, coder->id, "is refactoring", 0);
        smart_sleep(coder->sim->refactor_time, coder->sim);
    }
    
}
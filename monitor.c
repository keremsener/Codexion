/* *********************************************************************** */
/*                                                                         */
/*                                                     :::      ::::::::   */
/* monitor.c                                         :+:      :+:    :+:   */
/*                                                 +:+ +:+         +:+     */
/* By: ksener <ksener@student.42kocaeli.com.tr   +#+  +:+       +#+        */
/*                                             +#+#+#+#+#+   +#+           */
/* Created: 2026/11/30 14:30:48 by ksener          #+#    #+#              */
/* Updated: 2026/11/30 14:30:58 by ksener          ###   ########.fr       */
/*                                                                         */
/* *********************************************************************** */

#include "codexion.h"

static void wake_all_dongles(t_sim *sim)
{
    int i;

    i = 0;
    while (i < sim->num_coders)
    pthread_mutex_lock(&sim->dongles[i].mutex);
    pthread_cond_broadcast(&sim->dongles[i].cond);
    pthread_mutex_unlock(&sim->dongles[i].mutex);
}
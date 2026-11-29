#include "codexion.h"

long priority_calculate(t_sim *sim, t_coder *coder)
{
    long    value;

    if (sim->is_edf == 1)
    {
    	pthread_mutex_lock(&sim->sim_mutex);
        value = coder->last_compile + sim->burnout_time;
        pthread_mutex_unlock(&sim->sim_mutex);
        return (value);
    }
    return (get_time_ms());
}

static struct timespec ms_to_timespec(long ms)
{
    struct timespec ts;

    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (ms % 1000) * 1000000L;
    return (ts);
}

static void release_one_dongle(t_dongle *dongle, t_sim *sim)
{
    pthread_mutex_lock(&dongle->mutex);
    dongle->is_taken = 0;
    dongle->available_at = get_time_ms() + sim->cooldown;
    pthread_cond_broadcast(&dongle->cond);
    pthread_mutex_unlock(&dongle->mutex);
}

static int take_one_dongle(t_dongle *dongle, t_coder *coder)
{
    pthread_mutex_lock(&dongle->mutex);
    heap_push(dongle, coder->id, priority_calculate(coder->sim, coder));
}
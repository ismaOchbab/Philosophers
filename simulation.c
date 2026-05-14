#include "philo.h"


void    *dinner_simulation(void *data)
{
    t_philo *philo;

    philo = (t_philo *)data;
    //spinlock
    wait_all_threads(philo->table);
    while (!simulation_finished(philo->table))
    {
        if (philo->full)
            break ;
        
    }
}

void    sim_start(t_table *table)
{
    int i;

    i = 0;
    if (table->nbr_limit_meals == 0)
    {
        return ;
    }
    else if (table->philo_nbr == 1)
    {

    }
    else
    {
        while (i++ < table->philo_nbr)
            safe_thread(&table->philos[i].thread_id, dinner_simulation, &table->philos[i], CREATE);
    }
    table->start_simulation = gettime(MILLISECONDS);
    set_bool(&table->table_mutex, &table->all_threads_ready, true);
    i = 0;
    while(i++ < table->philo_nbr)
        safe_thread(&table->philos[i].thread_id, NULL, NULL, JOIN);
}
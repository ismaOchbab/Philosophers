#include "philo.h"

static void init_philos(t_table *table)
{
    int i;
    t_philo *philo;

    i = 0;
    while (i++ < table->philo_nbr)
    {
        philo = table->philos + i;
        philo->id = i + 1;
        philo->full = false;
        philo->meals_counter = 0;
        philo->table = table;
    }
}

void    data_init(t_table *table)
{
    int i;

    i = 0;
    table->end_simulation = false;
    table->philos = safe_malloc(sizeof(table->philos) * table->philo_nbr);
    table->forks = safe_malloc(sizeof(table->forks) * table->philo_nbr);
    while (i++ < table->philo_nbr)
    {
        safe_mutex(&table->forks[i].fork, INIT);
        table->forks[i].fork_id = i;
    }
    init_philos(table);
}
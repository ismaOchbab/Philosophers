#include "philo.h"
/*
spinlock : wait for all threads to be created
*/
void    wait_all_threads(t_table *table)
{
    while(!get_bool(&table->table_mutex, &table->all_threads_ready))
        ;
}
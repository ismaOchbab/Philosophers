#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdbool.h>
# include <pthread.h>
# include <sys/time.h>
# include <limits.h>
# include <errno.h>

# define RST    "\033[0m"   //RESET COLOR
# define BR    "\033[1;31m"   //BOLD RED COLOR
# define BG    "\033[1;32m"   //BOLD RED COLOR

typedef pthread_mutex_t t_mtx;
typedef struct s_philo t_philo;
typedef struct s_fork t_fork;
typedef struct s_table t_table;

typedef enum    e_opcode
{
    LOCK,
    UNLOCK,
    INIT,
    DESTROY,
    CREATE,
    JOIN,
    DETACH
}               t_opcode;

typedef enum    e_time_code
{
    SECONDS,
    MILLISECONDS,
    MICROSECONDS
}               t_time_code;

struct s_philo
{
    int         id;
    long        meals_counter;
    bool        full;
    long        last_meal_time; // time from last meal in ms
    t_fork      *first_fork;
    t_fork      *second_fork;
    pthread_t   thread_id;
    t_table     *table;

};

struct s_fork
{
    t_mtx   fork;
    int     fork_id;
};

struct s_table
{
    long    philo_nbr;
    long    time_to_die;
    long    time_to_sleep;
    long    time_to_eat;
    long    nbr_limit_meals;
    long    start_simulation;
    bool    end_simulation;
    bool    all_threads_ready;
    t_fork  *forks;
    t_philo *philos;
    t_mtx   table_mutex;
};

//utils.c
void    error_exit(const char *error);
long    gettime(t_time_code time_code);
void    precise_usleep(long usec, t_table *table);

//parse.c
void    parse_input(t_table *table, char **av);

//safe_functions.c
void    *safe_malloc(size_t size);
void    safe_thread(pthread_t *thread, void *(*func)(void *), void *data,
            t_opcode opcode);
void    safe_mutex(t_mtx *mutex, t_opcode opcode);

//init
void    data_init(t_table *table);

//setters and getters
void    set_bool(t_mtx *mutex, bool *dest, bool value);
bool    get_bool(t_mtx *mutex, bool *value);
void    set_long(t_mtx *mutex, long *dest, long value);
long    get_long(t_mtx *mutex, long *value);
bool    simulation_finished(t_table *table);

//synchro
void    wait_all_threads(t_table *table);

#endif
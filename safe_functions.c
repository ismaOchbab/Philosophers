#include "philo.h"

/*
** helper functions with predefined controls
*/

void    *safe_malloc(size_t size)
{
    void    *ret;

    ret = malloc(size);
    if (!ret)
        error_exit("malloc error !!");
    return (ret);
}

static void handle_mutex_error(int status, t_opcode opcode)
{
    if (status == 0)
        return ;
    if (status == EINVAL && (opcode == LOCK || opcode == UNLOCK))
        error_exit("The value specified by mutex is invalid");
    else if (status == EINVAL && (opcode == INIT || opcode == DESTROY))
        error_exit("The value specified by attr is invalid");
    else if (status == EDEADLK)
        error_exit("Deadlock would occur");
    else if (status == EPERM)
        error_exit("current thread does not hold a lock on mutex");
    else if (status == ENOMEM)
        error_exit("not enough memory to create another mutex");
    else if (status == EBUSY)
        error_exit("Mutex is locked");
}

void    safe_mutex(t_mtx *mutex, t_opcode opcode)
{
    if (opcode == LOCK)
        handle_mutex_error(pthread_mutex_lock(mutex), opcode);
    else if (opcode == UNLOCK)
        handle_mutex_error(pthread_mutex_unlock(mutex), opcode);
    else if (opcode == INIT)
        handle_mutex_error(pthread_mutex_init(mutex, NULL), opcode);
    else if (opcode == DESTROY)
        handle_mutex_error(pthread_mutex_destroy(mutex), opcode);
    else
        error_exit("Wrong opcode for mutex handling");
}

static void handle_thread_error(int status, t_opcode opcode)
{
    if (status == 0)
        return ;
    if (status == EAGAIN)
        error_exit("No ressources to create another thread");
    else if (status == EPERM)
        error_exit("the caller does not have permission");
    else if (status == EINVAL && opcode == CREATE)
        error_exit("invalid value attr");
    else if (status == EINVAL && (opcode == JOIN || opcode == DETACH))
        error_exit("The value specified by thread is not joinable");
    else if (status == ESRCH)
        error_exit("No thread could be found corresponding to that"
            "specified ID");
    else if (status == EDEADLK)
        error_exit("A deadlock was detected");
}

void    safe_thread(pthread_t *thread, void *(*func)(void *), void *data,
            t_opcode opcode)
{
    if (opcode == CREATE)
        handle_thread_error(pthread_create(thread, NULL, func, data), opcode);
    else if (opcode == JOIN)
        handle_thread_error(pthread_join(*thread, NULL), opcode);
    else if (opcode == DETACH)
        handle_thread_error(pthread_detach(*thread), opcode);
    else
        error_exit("wrong opcode for safe_thread");
}

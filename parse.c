#include "philo.h"

static inline bool is_space(char c)
{
    return ((c >= 9 && c <= 13) || c == 32);
}

static inline bool is_digit(char c)
{
    return (c >= '0' && c <= '9');
}

static const char   *valid_input(const char *str)
{
    int len;
    const char  *ret;

    len = 0;
    while (is_space(*str))
        str++;
    if (*str == '+')
        str++;
    else if (*str == '-')
        error_exit("Only positive numbers are accepted");
    if (!is_digit(*str))
        error_exit("The input must contain numbers only");
    ret = str;
    while (is_digit(*str))
    {
        ++len;
        ++str;
    }
    if (len > 10)
        error_exit("Input > INT MAX !");
    return (ret);
}

static long ft_atol(const char *str)
{
    long    num;

    num = 0;
    str = valid_input(str);
    while (is_digit(*str))
    {
        num = num * 10 + (*str - '0');
        ++str;
    }
    if (num > INT_MAX)
        error_exit("Input > INT MAX !");
    return (num);
}

void parse_input(t_table *table, char **av)
{
    table->philo_nbr = ft_atol(av[1]);
    table->time_to_die = ft_atol(av[2]) * 1e3;
    table->time_to_eat = ft_atol(av[3]) * 1e3;
    table->time_to_sleep = ft_atol(av[4]) * 1e3;
    if (table->time_to_die < 6e4
        || table->time_to_eat < 6e4
        || table->time_to_sleep < 6e4)
        error_exit("Timestamps should be > 60 ms");
    if (av[5])
        table->nbr_limit_meals = ft_atol(av[5]);
    else
        table->nbr_limit_meals = -1;
}
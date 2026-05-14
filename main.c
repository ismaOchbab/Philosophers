#include "philo.h"

int main(int ac, char **av)
{
    t_table table;
    if (ac == 5 || ac == 6)
    {
        parse_input(&table, av);
        // data_init(&table);
        // start_simulation(&table);
        // clean_table(&table);
    }
    else
    {
        error_exit("Wrong input:\n"
                "Correct is ./philo 5 200 500 300 [5]");
    }
    printf("%li\n", table.nbr_limit_meals);
    return (0);
}
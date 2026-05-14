#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>


typedef struct point
{
    int x, y;
    pthread_mutex_t point_mutex;
}   point;


void *routine(void *arg)
{
    point *p;
    p = (point *)arg;
    // pthread_mutex_lock(&p->point_mutex);
    p->x = 42;
    // pthread_mutex_unlock(&p->point_mutex);

    return (NULL);
}

int main()
{
    // pthread_t th;
    // point *p = malloc(sizeof(point));
    
    // pthread_mutex_init(&p->point_mutex, NULL);
    // pthread_mutex_lock(&p->point_mutex);
    // p->x = 4200;
    // pthread_mutex_unlock(&p->point_mutex);
    // pthread_create(&th, NULL, routine, p);
    // pthread_join(th, NULL);

    // printf("p->x = %d\n", p->x);
    // free(p);

    return (0);
}
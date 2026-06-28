#include "start_data.h"


void *work_time(void *arg){
    t_worker *worker_thread = (t_worker *)arg;
    t_counter *counter = worker_thread->counter;
    int i = 0;
    pthread_mutex_lock(&counter->mutex);
    int tmp = counter->ctr; 
    printf("worker id %d start working with value counter %d\n", worker_thread->id, counter->ctr);
    while( i < 10000){
        tmp += 1;
        i ++;
    }
    counter->ctr = tmp;
    printf("-- The worker %d increast the counter to %d\n", worker_thread->id, counter->ctr);
    pthread_mutex_unlock(&counter->mutex);
    return (NULL);
}

int main(){
    t_worker workers[5];
    t_counter *counter;

    int i = 0;
    printf("start counter increament programe\n");
    counter = (t_counter *)malloc(sizeof(t_counter));
    counter->ctr = 0;
    counter->max = 20;
    counter->min = -10;
    while( i < 5){
        workers[i].counter = counter;
        workers[i].id = i + 1;
        pthread_create(&workers[i].thread, NULL, work_time, &workers[i]); 
        i ++;
    }
    i = 0;
    while(i < 5){
        pthread_join(workers[i].thread, NULL);
        i++;
    }
    printf("the new value of counter %d\n", counter->ctr);
}
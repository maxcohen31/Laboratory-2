/*
    Thread Pools in C 
    Code from CodeVault 

    --------------------                   -------------
    | 4x threads in TP |                   |Main thread|
    --------------------                   -------------
         | wait and get a task                  |                     |
         v                                      |
    -------------                               | insert + create a task
    |Task queue |<------------------------------|
    -------------

    As an exercise each task has to compute the result and the main thread have it printed.
*/

#define _GNU_SOURCE
#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>

#define THREAD_NUM 4

typedef struct task 
{
    int (*task_function)(int, int);
    int arg1;
    int arg2;
    pid_t thread_id;
} task;


task task_queue[256];
int result_array[256];
int idx_res = 0;
int task_count = 0;
pthread_mutex_t mux_queue;
pthread_mutex_t mux_result;
pthread_cond_t cv_result;
pthread_cond_t cv_queue;

int shutdown = 0;

int sum(int a, int b)
{
    return a + b;
}

int prod(int a, int b)
{
    return a * b;
}
int execute_task(task *task)
{
   return task->task_function(task->arg1, task->arg2);
}

void submit_task(task t)
{
    pthread_mutex_lock(&mux_queue);
    task_queue[task_count++] = t;
    pthread_cond_signal(&cv_queue);
    pthread_mutex_unlock(&mux_queue);
}

void *start_thread(void *arg)
{
    while (1)
    {
        task t;
        pthread_mutex_lock(&mux_queue);
        while (task_count == 0 && shutdown == 0) pthread_cond_wait(&cv_queue, &mux_queue);
        if (task_count == 0 && shutdown == 1) 
        {
            pthread_mutex_unlock(&mux_queue);
            break;
        }
        t = task_queue[0];
        for (int i = 0; i < task_count-1; i++)
        {
            task_queue[i] = task_queue[i+1];
        }
        task_count--;
        pthread_mutex_unlock(&mux_queue);
        /* Esegue il task */
        int res = execute_task(&t);
        /* Inserimento nell'array dei risultati */
        pthread_mutex_lock(&mux_result);
        result_array[idx_res++] = res;
        pthread_cond_signal(&cv_result);
        pthread_mutex_unlock(&mux_result);

    }
    return NULL;
}

int main(int argc, char **argv)
{
    srand(time(NULL));
    pthread_t th[THREAD_NUM];
    pthread_mutex_init(&mux_queue, NULL);
    pthread_mutex_init(&mux_result, NULL);
    pthread_cond_init(&cv_queue, NULL);
    pthread_cond_init(&cv_result, NULL);
    for (int i = 0; i < THREAD_NUM; i++)
    {
        if (pthread_create(&th[i], NULL, &start_thread, NULL) != 0) 
        {
            fprintf(stderr, "Error crating threads\n");
        }
    }

    for (int i = 0; i < 10; i++)
    {
        task t = { .task_function = (i % 2 == 0) ? &sum : &prod, .arg1=rand()%100, .arg2=rand()%100, .thread_id = gettid() };
        submit_task(t);
    }


    /* Shutdown */
    pthread_mutex_lock(&mux_queue);
    shutdown = 1;
    pthread_cond_broadcast(&cv_queue);
    pthread_mutex_unlock(&mux_queue);
    
    for (int i = 0; i < idx_res; i++)
    {
        printf("Thread:%d -> %d\n", task_queue[i].thread_id ,result_array[i]);
    }
    
    /* Join dei worker */
    for (int i = 0; i < THREAD_NUM; i++)
    {
        if (pthread_join(th[i], NULL) != 0) 
        {
            fprintf(stderr, "Error crating threads\n");
        }
    }

    pthread_mutex_destroy(&mux_queue);
    pthread_mutex_destroy(&mux_result);
    pthread_cond_destroy(&cv_queue);
    pthread_cond_destroy(&cv_result);
    return 0;
}






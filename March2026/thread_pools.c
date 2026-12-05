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


*/

#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>

#define THREAD_NUM 3

typedef struct task 
{
    int a;
    int b;
} task;

task task_queue[256];
int task_count = 0;
pthread_mutex_t mux_queue;
pthread_cond_t cv_queue;

void execute_task(task *task)
{
    int res = task->a + task->b;
    printf("The sum of %d + %d is %d", task->a, task->b, res);
}

void submit_task(task t)
{
    pthread_mutex_lock(&mux_queue);
    task_queue[task_count++] = t;
    pthread_mutex_unlock(&mux_queue);
    pthread_cond_signal(&cv_queue);
}

void *start_thread(void *arg)
{
    while (1)
    {
        task t;
        pthread_mutex_lock(&mux_queue);
        while (task_count == 0) pthread_cond_wait(&cv_queue, &mux_queue);
        t = task_queue[0];
        for (int i = 1; i < task_count; i++)
        {
            task_queue[i] = task_queue[i+1];
        }
        task_count--;
        pthread_mutex_unlock(&mux_queue);
        execute_task(&t);
    }
}

int main(int argc, char **argv)
{
    srand(time(NULL));
    task t1 = { .a = 5, .b = 10 };
    execute_task(&t1);
    pthread_t th[THREAD_NUM];
    pthread_mutex_init(&mux_queue, NULL);
    for (int i = 0; i < THREAD_NUM; i++)
    {
        if (pthread_create(&th[i], NULL, &start_thread, NULL) != 0) 
        {
            fprintf(stderr, "Error crating threads\n");
        }
    }

    for (int i = 0; i < 10; i++)
    {
        task t = { .a = rand() % 100, .b = rand() % 100 };
        submit_task(t);
    }

    for (int i = 0; i < THREAD_NUM; i++)
    {
        if (pthread_join(th[i], NULL) != 0) 
        {
            fprintf(stderr, "Error crating threads\n");
        }
    }
    pthread_mutex_destroy(&mux_queue);
    return 0;
}






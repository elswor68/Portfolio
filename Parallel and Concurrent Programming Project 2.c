//Braden Elsworth
//Parallel and Concurrent Programming Project 2 (Pthreads)

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define N 16384

typedef struct
{
  int number;
  int count;
  int factors[64];
} NumberInfo;

int *numbers;        //All 16384 random numbers
NumberInfo *results; //All 16384 finished structs
long thread_count;   //How many total threads

struct thread_args
{
  long my_rank;
};

void Build_number_info(NumberInfo *ptr, int n)
{
  ptr->number = n;
  ptr->count = 0;

  for (int i = 1; i <= n; i++)
    {
      if (n % i == 0)
	{
	  ptr->factors[ptr->count] = i;
	  ptr->count++;
	}
    }
}

void *Thread_work(void *args)
{
  struct thread_args *t_args = (struct thread_args *) args;
  long my_rank = t_args->my_rank;

  long base = N / thread_count;
  long rem = N % thread_count;

  long my_count = base;
  long start = my_rank * base;

  if (my_rank < rem)
    {
      my_count = base + 1;
      start = start + my_rank;
    }
  else
    {
      start = start + rem;
    }

  for (long i = start; i < start + my_count; i++)
    {
      Build_number_info(&results[i], numbers[i]);
    }

  return NULL;
}
  

int main(void)
{
  thread_count = sysconf(_SC_NPROCESSORS_ONLN);

  pthread_t *thread_handles = malloc(thread_count * sizeof(pthread_t));
  struct thread_args *t_args = malloc(thread_count * sizeof(struct thread_args));

  numbers = malloc(N * sizeof(int));
  results = malloc(N * sizeof(NumberInfo));

  //srand uses a fixed seed for rand() and celebrates the sixers
  srand(76);

  for (int i = 0; i < N; i++)
    {
      numbers[i] = rand() % 4096 + 1;
    }

  for (long t = 0; t < thread_count; t++)
    {
      t_args[t].my_rank = t;
      pthread_create(&thread_handles[t], NULL, Thread_work, (void *) &t_args[t]);
    }

  for (long t = 0; t < thread_count; t++)
    {
      pthread_join(thread_handles[t], NULL);
    }

  for (int i = 0; i < 10; i++)
    {
      int idx = rand() % N;
      NumberInfo *e = &results[idx];

      printf("Index %d: number = %d, factor count = %d\n factors:", idx, e->number, e->count);

      for (int j = 0; j < e->count; j++)
	{
	  printf(" %d", e->factors[j]);
	}
      printf("\n\n");
    }

  //Free up memory after threads complete
  free(thread_handles);
  free(t_args);
  free(numbers);
  free(results);

  return 0;
}

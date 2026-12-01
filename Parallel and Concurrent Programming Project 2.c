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

//Pthreads has no built in rank so main gives each thread one through this struct
struct thread_args
{
  long my_rank;
};

//Build_number_info takes a number n and fills in one NumberInfo for it
void Build_number_info(NumberInfo *ptr, int n)
{
  ptr->number = n;
  ptr->count = 0;

  //Try every number from 1 to n.
  //If n divides evenly by i with a remainder of 0, then i is a factor
  for (int i = 1; i <= n; i++)
    {
      if (n % i == 0)
	{
	  ptr->factors[ptr->count] = i;
	  ptr->count++;
	}
    }
}

//The function every thread runs, takes a void and returns a void
void *Thread_work(void *args)
{
  //Turn the void back into struct to get this thread's rank
  struct thread_args *t_args = (struct thread_args *) args;
  long my_rank = t_args->my_rank;

  long base = N / thread_count; //How many numbers each thread gets at minimum
  long rem = N % thread_count;  //Leftover numbers if thread_count doesn't divide N evenly

  long my_count = base;
  long start = my_rank * base;

  //This thread is one of the first rem threads so it takes one extra
  if (my_rank < rem)
    {
      my_count = base + 1;
      start = start + my_rank;
    }
  //Every extra was already taken before this thread so shift by rem
  else
    {
      start = start + rem;
    }

  //Each thread only works on its own to avoid race conditions
  for (long i = start; i < start + my_count; i++)
    {
      Build_number_info(&results[i], numbers[i]);
    }

  return NULL;
}
  

int main(void)
{
  //Gets the number of cores on the machine and uses that many threads
  thread_count = sysconf(_SC_NPROCESSORS_ONLN);

  //Using malloc to reserve space for the thread handles and one args struct per thread
  pthread_t *thread_handles = malloc(thread_count * sizeof(pthread_t));
  struct thread_args *t_args = malloc(thread_count * sizeof(struct thread_args));

  //Reserving space for all the numbers and all the structs
  numbers = malloc(N * sizeof(int));
  results = malloc(N * sizeof(NumberInfo));

  //srand uses a fixed seed for rand() and celebrates the sixers
  srand(76);

  //Rand gives a number between 0 and 4095 and shifts +1 to the right
  for (int i = 0; i < N; i++)
    {
      numbers[i] = rand() % 4096 + 1;
    }

  //Create the threads, each with their own rank and run Thread_work
  for (long t = 0; t < thread_count; t++)
    {
      t_args[t].my_rank = t;
      pthread_create(&thread_handles[t], NULL, Thread_work, (void *) &t_args[t]);
    }

  //Main waits until all threads finish then goes to print
  for (long t = 0; t < thread_count; t++)
    {
      pthread_join(thread_handles[t], NULL);
    }

  //Main thread prints 10 random structs
  for (int i = 0; i < 10; i++)
    {
      //pick a random position
      int idx = rand() % N;
      //point at the struct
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

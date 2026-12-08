//Braden Elsworth
// Parallel and Concurrent Programming Project 3 (OpenMP)

#include <stdio.h>
#include <stdlib.h>

//Guarding OpenMP so we can run with and without
#ifdef _OPENMP
#   include <omp.h>
#endif

#define N 16384

typedef struct
{
  int number;
  int count;
  int factors[64];
} NumberInfo;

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

int main(int argc, char *argv[])
{
  //Get number of threads from command line
  #ifdef _OPENMP
    int thread_count = strtol(argv[1], NULL, 10);
  #endif
  
  //Reserving space for all the numbers and all the structs
  int *numbers = malloc(N * sizeof(int));
  NumberInfo *results = malloc(N * sizeof(NumberInfo));

  //srand uses a fixed seed for rand() and celebrates the sixers
  srand(76);

  //Rand gives a number between 0 and 4095 and shifts +1 to the right
  for (int i = 0; i < N; i++)
    {
      numbers[i] = rand() % 4096 + 1;
    }

  //Pgragma call to parallelize the loop
  //I originally ran with auto schedule and changed to dynamic 64. I didn't see any results in output, however dynamic should run better by dividing the workload into chunks of 64 without excessive scheduling.
# pragma omp parallel for num_threads(thread_count) schedule(dynamic, 64)
  for (int i = 0; i < N; i++)
    {
      Build_number_info(&results[i], numbers[i]);
    }

  //Main thread prints 10 random structs
  for (int i = 0; i < 10; i++)
    {
      //picks random position
      int idx = rand() % N;
      //points to the struct
      NumberInfo *e = &results[idx];

      printf("Index %d: number = %d, factor count = %d\n factors:", idx, e->number, e->count);

      for (int j = 0; j < e->count; j++)
	{
	  printf(" %d", e->factors[j]);
	}
      printf("\n\n");
    }

  //Free up memory after threads complete
  free(numbers);
  free(results);

  return 0;
}

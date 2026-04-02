/*
	Name: Lab#2
	Copyright: 2021-22
	Author: Prof. Joao Costa
	Date: 06/04/22 17:24
	Description: 
		Parallelizing an inner loop with dependences
	
			for (iter=0; iter<numiter; iter++) {
				for (i=0; i<size-1; i++) {
					V[i] = f( V[i], V[i+1] );
				}
			}
*/

#include<stdio.h>
#include<stdlib.h>
#include<omp.h>
#include<string.h>

#define TOTALSIZE 1000
#define NUMITER 200

/*
* DUMMY FUNCTION
*/
#define f(x,y)	((x+y)/2.0)


/* MAIN: PROCESS PARAMETERS */
int main(int argc, char *argv[]) {
  omp_set_num_threads(4);

  /* VARIABLES */
  int i, iter;

  /* DECLARE VECTOR AND AUX DATA STRUCTURES */
  double *V = (double *) malloc(TOTALSIZE * sizeof(double));
  double *V_copy = (double *) malloc(TOTALSIZE * sizeof(double));

  /* 1. INITIALIZE VECTOR */
  for(i = 0; i < TOTALSIZE; i++) {
    V[i]= 0.0 + i;
  }

  /* 2. ITERATIONS LOOP */
#pragma omp parallel private(i, iter)
{ 
  for(iter = 0; iter < NUMITER; iter++) {

    #pragma omp single
    memcpy(V_copy, V, sizeof(double) * TOTALSIZE);

    #pragma omp for
      for(i = 0; i < TOTALSIZE-1; i++) {
        V[i] = f(V_copy[i], V_copy[i+1]);
      }
    
    /* 2.2. END ITERATIONS LOOP */
  }

}

  /* 3. OUTPUT FINAL VALUES */
  printf("Output:\n"); 
  for(i = 0; i < TOTALSIZE; i++) {
    printf("%4d %f\n", i, V[i]);
  }

}

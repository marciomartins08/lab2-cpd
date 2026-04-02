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
#define OMP_NUM_THREADS 4

/*
* DUMMY FUNCTION
*/
#define f(x,y)	((x+y)/2.0)


/* MAIN: PROCESS PARAMETERS */
int main(int argc, char *argv[]) {
  omp_set_num_threads(OMP_NUM_THREADS);

  /* VARIABLES */
  int i, iter;

  /* DECLARE VECTOR AND AUX DATA STRUCTURES */
     double *V_A = (double *) malloc(TOTALSIZE * sizeof(double));
     double *V_B = (double *) malloc(TOTALSIZE * sizeof(double));

  /* 1. INITIALIZE VECTOR */
  for(i = 0; i < TOTALSIZE; i++) {
        V_A[i] = i + 0.0;
        V_B[i] = i + 0.0;
  }
    double *src = V_A;
    double *dest = V_B;


  /* 2. ITERATIONS LOOP */
#pragma omp parallel private(i, iter)
{ 
  for(iter = 0; iter < NUMITER; iter++) {

    #pragma omp for
    for(i = 0; i < TOTALSIZE - 1; i++){
        dest[i] = f(src[i], src[i + 1]);
    }

    #pragma omp single
    {
        double *temp = src;
        src = dest;
        dest = temp;
    }
    
    /* 2.2. END ITERATIONS LOOP */
  }

}

  /* 3. OUTPUT FINAL VALUES */
  printf("Output:\n"); 
  for(i = 0; i < TOTALSIZE; i++) {
    printf("%4d %f\n", i, src[i]);
  }

}

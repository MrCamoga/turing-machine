#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Get k-th n-state turing machine. Return value: -1 if symmetric, number of symmetric rules otherwise
int turingmachine(char rule[][2][3], long long k, int n) {
	int state = 1;
	int base = 4*(n+1);
	rule[0][0][0] = k&1;
	rule[0][0][1] = 1;
	rule[0][0][2] = (k >> 1)&1;
	k >>= 2;
	while(state < 2*n) {
		int r = k%base;
		k = k/base;
		rule[state>>1][state&1][0] = r&1;
		rule[state>>1][state&1][1] = r&2 ? 1:-1;
		rule[state>>1][state&1][2] = (r>>2)-1;
		state++;
	}
/*	if(
		rule[0][0][1] == -1 || // x2 reduction
		rule[0][0][2] > 1 // x(n-1) reduction if != 0
	) return -1;
*/	return 2*(1+(n-2)*(rule[0][0][2] == 1));
}

long long num_machines(int n) {
	long long base = 16*(n+1)*(n+1);
	long long res = 1;
	for(int i = 0; i < n; i++) {
		res *= base;
	}
	return res;
}

long long num_reduced_machines(int n) {
	return num_machines(n)/(n+1);
}

int main(int argc, char* argv[]) {
	if(argc < 2) {
		printf("Usage: ./busybeaver <number of states>\n");
		return 0;
	}
	char tape[2048] = {0};
	int n = atoi(argv[1]);
	int BB[] = {-1,1,6,21,107,47176870};
	char rule[n][2][3];
	long long halting = 0;
	int maxsteps = 0;
	long long sumsteps = 0;
	long long nummachines = num_reduced_machines(n);
	long long *histogram = (long long*)calloc(BB[n]+1,sizeof(long long));
	for(long long i = 0; i < nummachines; i++) {
		if(i%1000000 == 0) { printf("%lld/%lld, %f\r", i, nummachines, i/(double)nummachines); fflush(stdout); }
		int symmetric = 0;
		if((symmetric = turingmachine(rule,i,n)) < 0) continue;
		int x = 1024;
		int state = 0;
		int steps = 0;
		int ones = 0;
		for(int j = 0; j < 2048; j++) tape[j] = 0;
		while(state != -1 && steps <= BB[n] && x >= 0 && x < 2048) {
			char *ex = rule[state][tape[x]];
			state = ex[2];
			tape[x] = ex[0];
			x += ex[1];
			steps++;
		}
		if(state==-1) {
			histogram[steps] += symmetric;
			sumsteps += steps*symmetric;
			if(steps > maxsteps) maxsteps = steps;
			halting += symmetric;
		}
	}
	halting += nummachines; // Adding rules that halt immediately
	sumsteps += nummachines;
	histogram[1] = nummachines;
	printf("\n");
	printf("Halting machines: %lld\n",halting);
	printf("Number of machines: %lld\n",num_machines(n));
	printf("BB(%d) = %d\n",n,maxsteps);
	printf("Sum of all halting machines: %lld\n", sumsteps);
	printf("Histogram of steps:\n");
	for(int i = 0; i < BB[n]+1; i++) printf("%d steps: %lld\n",i,histogram[i]);
	return 0;
}

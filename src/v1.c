#include <stdio.h>
#include <stdint.h>
#include "gsleep.c"
#include "clear.c"

typedef struct {
    uint64_t state;
} RNG;
//THIS STORES INFORMATION THAT THE GENERATOR CREATES

void rng_init(RNG * rng, uint64_t seed) {
    rng->state = seed;
    if (rng->state == 0) {
	rng->state = 1;
    }
}
//A STATE OF ZERO IS PROBLAMATIC, THIS PREVENTS IT BY SWITCHING TO 1

//state = (state * multiplier + increment) % modulus
//MULTUPLIER: controls how the previous number is transformed
//INCREMENT: adds variation
//MODULUS: limits the max size (if you don't... poor CPU, man)

uint64_t rng_next(RNG *rng) {
    //these are magic numbers, chosen for decen distrib
    const uint64_t multiplier = 6364136223846793005ULL;
    const uint64_t increment = 1442695040888963407ULL;

    /*this is the actual random calculation.. jesus christ
     * 30 something lines and we aren't done...
     *
     * if multuplication goes past 64bits, extras are discarded
     * natural wrap around*/

    rng->state = rng->state * multiplier + increment;
    return rng->state;
}


int random_int(RNG *rng, int minimum, int maximum) {
    uint64_t random = rng_next(rng);
    //random 64bit int

    uint64_t range = (maximum - minimum) + 1;
    return minimum + (random % range);
}


int main(void) {
    RNG rng; //create the object
    
    //seed the gen
    rng_init(&rng, time(NULL));
    int testnum = random_int(&rng, 1, 5);
    printf("TEST NUMBER: %d\n", testnum);
    
    gsleep(2);
    clear();
    puts("KAZUKI'S ROULETTE");
    gsleep(2);
    puts("VERSION: 01.00.00");
    gsleep(5);
    clear();

    while (1) {
	puts("1. GUESS | 2. EXIT");
        int choice;
	printf("INPUT: ");
	scanf("%d", &choice);

	if (choice == 1) {
	    int difficulty;
	    puts("0. EGO BOOSTER | 1. EASY [0-2] | 2. MEDIUM [0-10] | 3. HARD [0-1K] | 4. IMPOSSIBLE [0-1M]");
	    scanf("%d", &difficulty);

	    if (difficulty == 1) {
		rng_init(&rng, time(NULL));
		int computer_choice = random_int(&rng, 0, 2);
	        //change the computer_choice lower when debugging
		puts("\nZERO <-> TWO!");
		printf("GUESS: ");
	        int guess;
		scanf("%d", &guess);

		if (guess == computer_choice) {
		   clear();
		   puts("YOU WIN!");
		   break;
		} else {
		   clear();
		   puts("YOU LOST!");
		}
	    } else if (difficulty == 2) {
		rng_init(&rng, time(NULL));
		int computer_choice = random_int(&rng, 0, 10);
		//change the computer_choice lower when debugging
		puts("\nZERO <-> TEN!");
		printf("GUESS: ");
		int guess;
		scanf("%d", &guess);

		if (guess == computer_choice) {
		    clear();
		    puts("YOU WIN!");
		    break;
		} else {
		    clear();
		    puts("YOU LOST !");
		}
	    } else if (difficulty == 3) {
		rng_init(&rng, time(NULL));
		int computer_choice = random_int(&rng, 0, 1000);
		//change the computer_choice lower when debugging
		puts("\nZERO <-> ONE-THOUSAND!");
		printf("GUESS: ");
		int guess;
		scanf("%d", &guess);

		if (guess == computer_choice) {
		    clear();
		    puts("YOU WIN!");
		    break;
		} else {
		    clear();
		    puts("YOU LOST!");
		}
	    } else if (difficulty == 4) {
		rng_init(&rng, time(NULL));
		int computer_choice = random_int(&rng, 0, 1000000);
		//change the computer_choice lower when debugging
		puts("\nZERO <-> ONE-MILLION!");
		printf("GUESS: ");
		int guess;
		scanf("%d", &guess);

		if (guess == computer_choice) {
		    clear();
		    puts("YOU WIN!");
		    break;
		} else {
		    clear();
		    puts("YOU LOST!");
		}
	    } else if (difficulty == 0) {
		int computer_choice = 0;
		int guess;
		printf("\nGUESS: ");
		scanf("%d", &guess);

		if (guess == computer_choice) {
		    clear();
		    puts("YOU WINI! Ready to play the actual game?");
		} else {
		    clear();
		    puts("HOW DID YOU LOSE??");
		}
	    } else {
		clear();
		puts("INVALID INPUT.");
	    }
	} else if (choice == 2) {
	    clear();
	    puts("GOODBYE!");
	    break;
	} else {
	    puts("INVALID INPUT!");
	}
    }
    return 0;
}

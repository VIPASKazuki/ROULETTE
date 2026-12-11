/*You must include these files in the same dir as the program.
 *In order to use the program, you must type a header:
 	'#include "sleep.c"*/

void clear() {
	printf("\033[H\033[2J");
	printf("SCREEN CLEAR TEST SUCCESS.\n");
	printf("\033[H\033[2J");
}

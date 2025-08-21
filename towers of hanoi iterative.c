#include <stdio.h>
#include <math.h>

// Function to print a move
void printMove(char from, char to, int disk) {
    printf("Move disk %d from %c to %c\n", disk, from, to);
}

// Function to swap two rods
void swap(char *a, char *b) {
    char temp = *a;
    *a = *b;
    *b = temp;
}

int main() {
    int n,i,move;
    printf("Enter the number of disks: ");
    scanf("%d", &n);

    int totalMoves = pow(2, n) - 1;  // Total moves = 2^n - 1

    // Name the rods
    char src = 'S';   // Source
    char aux = 'A';   // Auxiliary
    char dest = 'D';  // Destination

    // If number of disks is even, swap destination and auxiliary
    if (n % 2 == 0) {
        swap(&dest, &aux);
    }

    // Positions of disks: disks[i] = position of disk i (1=src, 2=aux, 3=dest)
    int positions[n + 1];
    for ( i = 1; i <= n; i++) {
        positions[i] = 1; // Initially, all disks are in source rod
    }

    for (move = 1; move <= totalMoves; move++) {
        int diskToMove = 0;

        // Find the smallest disk that can move (based on move number)
        for (i = 1; i <= n; i++) {
            if (move % (int)pow(2, i - 1) == 0) {
                diskToMove = i;
                break;
            }
        }

        // Move diskToMove to the next rod in order (1->2->3->1)
        if (positions[diskToMove] == 1) {
            positions[diskToMove] = 2;
            printMove(src, aux, diskToMove);
        } else if (positions[diskToMove] == 2) {
            positions[diskToMove] = 3;
            printMove(aux, dest, diskToMove);
        } else {
            positions[diskToMove] = 1;
            printMove(dest, src, diskToMove);
        }
    }

    return 0;
}


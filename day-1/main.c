#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
FILE *fptr;

int globalCount = 0;

typedef struct {
    bool clockwise;
    int number;
} Instruction;

int rotate(int prevPos, Instruction instruction) {
    if (instruction.clockwise)
        return (prevPos + instruction.number) % 100;
    else
        return (prevPos - instruction.number + 100) % 100;;
}

Instruction translate(char line[]) {
    globalCount++;
    int clockwise = false;
    if (line[0] == 'R') {
        clockwise = true;
    }

    int number = atoi(line + 1);
    Instruction instruction = {clockwise, number};
    return instruction;
}

int main() {
    int prevPos = 50;
    fptr = fopen("input.txt", "r");
    if (fptr == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    char line[1024];
    Instruction instruction;
    int count = 0;
    while(fgets(line, sizeof(line), fptr) != NULL) {
        instruction = translate(line);
        prevPos = rotate(prevPos, instruction);
        if (prevPos == 0) {
            ++count;
        }
    }



    fclose(fptr);
    printf("Number of times the robot returns to the starting position: %d\n", count);
    return 0;
}

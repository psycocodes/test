#include <stdio.h>
#include <stdlib.h>

// [INPUT] 
// [FILE(fractionalknapsack.txt)]
// CAPACITY QUANTITY
// PROFIT[QUANTITY]
// WEIGHT[QUANTITY]

// [OUTPUT]
// [STDOUT]
// X[QUANTITY]

typedef struct{
    int* profitArray;
    int* weightArray;
    int quantity;
    int capacity;
} INPUT;

typedef struct{
    int profit;
    int weight;
    float ratio;
} object;

void swap(object *a, object *b){
    object temp = *a;
    *a = *b;
    *b = temp;
}

void sortByRatio(object *objectArray, int n){
    for(int i = 0; i < n - 1; i++){
        for(int j = 0; j < n - i - 1; j++){
            if(objectArray[j].ratio < objectArray[j + 1].ratio){
                swap(&objectArray[j], &objectArray[j + 1]);
            }
        }
    }
}

void* createArray(int n, size_t elementSize){
    return malloc(n*elementSize);
}

void parseArrayfromFile(FILE *file, int *array, int n){
    for (int i = 0; i < n; i++) {
        fscanf(file, "%d", &array[i]);
    }
}

void printArray(int *array, int n){
    for (int i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void parseKnapsackDatafromFile(char *filename, INPUT *input){
    FILE *file = fopen(filename, "r");
    if (file == NULL) exit(1);
    
    fscanf(file, "%d %d", &input->capacity, &input->quantity);

    input->profitArray = createArray(input->quantity, sizeof(int));
    input->weightArray = createArray(input->quantity, sizeof(int));

    parseArrayfromFile(file, input->profitArray, input->quantity);
    parseArrayfromFile(file, input->weightArray, input->quantity);
    
    fclose(file);
}

float* fractionalknapsack(int capacity, int quantity, object* objectArray){
    float* x = createArray(quantity, sizeof(int));
    for (int i = 0; i < quantity; i++) x[i] = 0.0f;
    int u = capacity;

    for(int i = 0; i < quantity; i++){
        if(objectArray[i].weight <= u){
            x[i] = 1.0f;
            u -= objectArray[i].weight;
        }
        else{
            x[i] = (float)u / objectArray[i].weight;
            break;
        }
    }

    return x;
}

void main(){
    INPUT input;
    parseKnapsackDatafromFile("fractionalknapsack.txt", &input);
    object* objectArray = createArray(input.quantity, sizeof(object));
    for (int i = 0; i < input.quantity; i++) {
        objectArray[i].profit = input.profitArray[i];
        objectArray[i].weight = input.weightArray[i];
        objectArray[i].ratio = (float)input.profitArray[i] / input.weightArray[i];
    }

    printArray(input.profitArray, input.quantity);
    printArray(input.weightArray, input.quantity);

    for (int i = 0; i < input.quantity; i++) {
        printf(
            "profit=%d weight=%d ratio=%.2f\n",
            objectArray[i].profit,
            objectArray[i].weight,
            objectArray[i].ratio
        );
    }

    sortByRatio(objectArray, input.quantity);

    float *outputArray =
        fractionalknapsack(
            input.capacity,
            input.quantity,
            objectArray
    );
    
    printf("\nX = ");

for(int i = 0; i < input.quantity; i++){
    printf("%.2f ", outputArray[i]);
}

printf("\n");
    free(objectArray);
    free(input.profitArray);
    free(input.weightArray);
}
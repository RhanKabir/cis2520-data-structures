#include <stdio.h>
#define ROWS 20
#define COLS 10

int key(int row[COLS]) {
    return row[0] + row[1] + row[2];
}

void swap(int arr[ROWS][COLS], int i, int j) {
    for (int k = 0; k < COLS; k++) {
        int temp = arr[i][k];
        arr[i][k] = arr[j][k];
        arr[j][k] = temp;
    }
}

void heapify(int arr[ROWS][COLS], int n, int i) {
    int largest = i;
    int left = 2*i + 1;
    int right = 2*i + 2;

    if (left < n && key(arr[left]) > key(arr[largest]))
        largest = left;
    if (right < n && key(arr[right]) > key(arr[largest]))
        largest = right;

    if (largest != i) {
        swap(arr, i, largest);
        heapify(arr, n, largest);
    }
}

int main(){
    FILE *fp = fopen("f.dat", "r");
    
    if (!fp) {
        printf("Error: file f.dat does not exist.\n");
        return 1;
    }

    int array[ROWS][COLS];

    for(int i = 0; i < 20; i++){
        for(int j = 0; j < 10; j++){
            fscanf(fp, "%d", &array[i][j]);
        }
    }

    fclose(fp);

     for (int i = ROWS/2 - 1; i >= 0; i--) {
        heapify(array, ROWS, i);
    }

    // Print heap in 20x10 format
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%02d", array[i][j]);
            if (j < COLS-1) printf(" ");
        }
        printf("\n");
    }

    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

float train[][2] = {
    {0, 0},
    {1, 2},
    {2, 4},
    {3, 6},
    {4, 8},
};

#define train_count (sizeof(train) / sizeof(train[0]))
// #define 

float rand_float(){
    return (float)rand() / (float)RAND_MAX;
}

float cost(float w, float b){
    float result = 0.0f;
    for(int i = 0; i < train_count; ++i){
        float x = train[i][0];
        float y = x * w;
        float d = train[i][1] - y;
        result += d * d;
        printf("actual: %f, expected %f: \n", y, train[i][1]);
    }
    result /= train_count;
    return result;
}

int main() {
    printf("Hello, World!\n");
    //y = x * w; model with x as input and w as a weight parameter
    srand(69); 
    float w = rand_float() * 1000.0f; 
    float b = rand_float() * 500.0f;
    float eps = 1e-3f;
    float rate = 1e-3f;
    printf("%f\n", w);
    // printf("MSE: %f\n", cost(w));
    // printf("MSE after epsillon %f\n", cost(w + eps * 2000.0f));
    // Gradient descent loop to minimize cost function in terms of w based on training data by iteratively updating w
    for(int iter = 0; iter < 500; ++iter){
        //numerical gradient calculation for w and b
        float dw = (cost(w + eps, b) - cost(w,b)) /eps; 
        float db = (cost(w, b + eps) - cost(w,b)) /eps;  
        float dcost = dw + db;
        printf("dcost: %f\n", dcost);
        //update w and b using the gradients
        w -= rate * dw; 
        b -= rate * db;
        printf("MSE: %f\n", w);
    }
    printf("--- Training complete ---\n");
    printf("Final MSE: %f\n", cost(w, b));
    printf("Trained w: %f\n", w);
    printf("Trained b: %f\n", b);
    return 0;
}
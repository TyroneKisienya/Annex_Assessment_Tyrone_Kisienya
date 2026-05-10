//line on imports the I/O library for input and output operations in C.
#include<stdio.h>

//code from Annex Technologies "Function Signature"
//Function signature for pthFactor, which takes number n and sort of index position p factor
long pthFactor(long n, long p) {
    // Your code here
    long count = 0; //counter for counting the number of factors found

    long factors [1000000]; //imaginary containers for stroing factors of n

    for (long i = 1; i * i <= n; i++) //iterate from to root of n
    {
        if (n % i == 0) //check of i divides n perfectly. As long as rem is 0 that is a factor
        {
            factors[count] = i; //store the factor in the array
            
            count++; //increment the factors count
        }
    }

    long total = count; //total number of factors found

    for (long i = count - 1; i >= 0; i--) //go backwords through the loop
    {
        if (factors[i] != n / factors[i]) //check to see if the paris are different if true add to total
        {
            total++; //add if the factors are different
        }
    }

    if (p > total) //if position of the factors is greater than total number of factors
    {
        //printf("P is larger than the total number of factors.\n"); //print error message
        
        return 0; //indicate an error by returning 0
    }

    if (p <= count) //check if it is inside created array of factors
    {
        return factors[p - 1]; //return the p-th factor from the array
    } else {
        return n / factors[total - p]; //return the corresponding factor from the end of the array
    }
}

int main() {
    long n, p;
    
    // Prompt the user for input
    //printf("Enter a number (n): ");
    scanf("%ld", &n);
    
    //printf("Enter the position of the factor (p): ");
    scanf("%ld", &p);
    
    // Call the function and print the result
    long result = pthFactor(n, p);
    
    // if (result != 0) {
    //     printf("The %ld-th factor of %ld is: %ld\n", p, n, result);
    // }
    
    return 0;
}

//remove the comments if you want to see the prompts and results when running the program.
//gcc plus pth_factor.c -o pth_factor
//./pth_factor to start the program and input values for n and p.
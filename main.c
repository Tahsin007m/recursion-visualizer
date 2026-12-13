/*
    RECURSION VISUALIZER
    
    Team sections:
        Syed Tahsin Reza      - Recursive algorithms and call recording
        Md. Mominul Alam      - Call-tree formatting and display
        Nahidul Islam Anim    - Induction-proof generation
        Nafij Hossain Lubdhak - Menu, input validation, and program integration
*/

#include <stdio.h>
#include <stdarg.h>

#define MAX_CALLS       50000
#define MAX_DEPTH       128
#define MAX_PROOF_LINES 24
#define MAX_LINE_LENGTH 180
#define LEFT_WIDTH     58

/* FUNCTION DECLARATIONS  */

typedef enum
{
    ALG_FACTORIAL = 1,
    ALG_FIBONACCI,
    ALG_SUM,
    ALG_POWER
} Algorithm;

typedef struct
{
    int callID;
    int algorithm;
    int firstArgument;
    int secondArgument;
    int parentID;
    int depth;
    long long result;
    int completed;
} CallRecord;

typedef struct
{
    char lines[MAX_PROOF_LINES][MAX_LINE_LENGTH];
    int count;
} Proof;

CallRecord callRecords[MAX_CALLS];
int callCount = 0;
int callStack[MAX_DEPTH];
int maximumDepth = 0;

void resetCallRecords(void);
int recordCall(Algorithm algorithm, int first, int second, int depth);
void finishCall(int callID, long long result);
long long factorial(int n, int depth);
long long fibonacci(int n, int depth);
long long sumNatural(int n, int depth);
long long powerInteger(int base, int exponent, int depth);
void buildProof(Algorithm algorithm, int first, int second, Proof *proof);
void printTwoPanels(Algorithm algorithm, int first, int second, long long result, const Proof *proof);
void runSelectedAlgorithm(Algorithm algorithm);
void showMenu(void);
int readInteger(const char *prompt, int minimum, int maximum);
const char *algorithmName(Algorithm algorithm);

/* ================================================================
   PERSON 1 - RECURSIVE ALGORITHMS AND CALL RECORDING
   A call is stored as one array entry. parentID connects a child
   call to the call that created it. No pointer-based nodes exist.
   ================================================================ */

void resetCallRecords(void)
{
    int i;

    callCount = 0;
    maximumDepth = 0;

    for (i = 0; i < MAX_DEPTH; i++)
    {
        callStack[i] = -1;
    }
}

int recordCall(Algorithm algorithm, int first, int second, int depth)
{
    int id;
    int parent;

    if (callCount >= MAX_CALLS || depth >= MAX_DEPTH)
    {
        return -1;
    }

    id = callCount;
    parent = -1;

    if (depth > 0)
    {
        parent = callStack[depth - 1];
    }

    callRecords[id].callID = id;
    callRecords[id].algorithm = algorithm;
    callRecords[id].firstArgument = first;
    callRecords[id].secondArgument = second;
    callRecords[id].parentID = parent;
    callRecords[id].depth = depth;
    callRecords[id].result = 0;
    callRecords[id].completed = 0;

    callStack[depth] = id;
    callCount++;

    if (depth > maximumDepth)
    {
        maximumDepth = depth;
    }

    return id;
}

void finishCall(int callID, long long result)
{
    if (callID >= 0 && callID < callCount)
    {
        callRecords[callID].result = result;
        callRecords[callID].completed = 1;
    }
}

/* Factorial:
   n! = n * (n - 1)! for n > 0
   0! = 1
*/
long long factorial(int n, int depth)
{
    int id = recordCall(ALG_FACTORIAL, n, 0, depth);
    long long result;

    if (n <= 1)
    {
        result = 1;
    }
    else
    {
        result = n * factorial(n - 1, depth + 1);
    }

    finishCall(id, result);
    return result;
}

/* Fibonacci:
   F(0) = 0, F(1) = 1
   F(n) = F(n - 1) + F(n - 2)
*/
long long fibonacci(int n, int depth)
{
    int id = recordCall(ALG_FIBONACCI, n, 0, depth);
    long long result;

    if (n == 0)
    {
        result = 0;
    }
    else if (n == 1)
    {
        result = 1;
    }
    else
    {
        long long left = fibonacci(n - 1, depth + 1);
        long long right = fibonacci(n - 2, depth + 1);
        result = left + right;
    }

    finishCall(id, result);
    return result;
}

/* Sum of first n natural numbers:
   S(0) = 0
   S(n) = n + S(n - 1)
*/
long long sumNatural(int n, int depth)
{
    int id = recordCall(ALG_SUM, n, 0, depth);
    long long result;

    if (n == 0)
    {
        result = 0;
    }
    else
    {
        result = n + sumNatural(n - 1, depth + 1);
    }

    finishCall(id, result);
    return result;
}

/* Integer power:
   base^0 = 1
   base^exponent = base * base^(exponent - 1)
*/
long long powerInteger(int base, int exponent, int depth)
{
    int id = recordCall(ALG_POWER, base, exponent, depth);
    long long result;

    if (exponent == 0)
    {
        result = 1;
    }
    else
    {
        result = base * powerInteger(base, exponent - 1, depth + 1);
    }

    finishCall(id, result);
    return result;
}


/* ================================================================
   PERSON 4 - MENU, INPUT VALIDATION, AND INTEGRATION
   ================================================================ */

int readInteger(const char *prompt, int minimum, int maximum)
{
    int value;
    int status;
    int character;

    while (1)
    {
        printf("%s", prompt);
        status = scanf("%d", &value);

        if (status == 1)
        {
            while ((character = getchar()) != '\n' && character != EOF)
            {
                /* Clear any extra characters from the input line. */
            }

            if (value >= minimum && value <= maximum)
            {
                return value;
            }

            printf("Please enter a value from %d to %d.\n",
                   minimum, maximum);
        }
        else
        {
            if (status == EOF)
            {
                printf("\nInput ended. Exiting.\n");
                return minimum - 1;
            }

            printf("Invalid input. Please enter a whole number.\n");

            while ((character = getchar()) != '\n' && character != EOF)
            {
                /* Clear invalid input. */
            }
        }
    }
}

void runSelectedAlgorithm(Algorithm algorithm)
{
    int first;
    int second = 0;
    long long result = 0;
    Proof proof;

    if (algorithm == ALG_FACTORIAL)
    {
        first = readInteger("Enter n (0 to 20): ", 0, 20);
    }
    else if (algorithm == ALG_FIBONACCI)
    {
        first = readInteger("Enter n (0 to 20): ", 0, 20);
    }
    else if (algorithm == ALG_SUM)
    {
        first = readInteger("Enter n (0 to 100): ", 0, 100);
    }
    else
    {
        first = readInteger("Enter the base (-10 to 10): ", -10, 10);

        second = readInteger("Enter exponent (0 to 18): ", 0, 18);
    }

    if (first < 0 && algorithm != ALG_POWER)
    {
        return;
    }

    if (algorithm == ALG_POWER && second < 0)
    {
        return;
    }

    resetCallRecords();

    if (algorithm == ALG_FACTORIAL)
    {
        result = factorial(first, 0);
    }
    else if (algorithm == ALG_FIBONACCI)
    {
        result = fibonacci(first, 0);
    }
    else if (algorithm == ALG_SUM)
    {
        result = sumNatural(first, 0);
    }
    else if (algorithm == ALG_POWER)
    {
        result = powerInteger(first, second, 0);
    }

    buildProof(algorithm, first, second, &proof);
    printTwoPanels(algorithm, first, second, result, &proof);
}


void showMenu(void)
{
    printf("\n");
    printf("=======================================================\n");
    printf("                 RECURSION VISUALIZER                  \n");
    printf("=======================================================\n");

    printf("  Recursion is easy to run but hard to trust.\n");
    printf("  Explore the call tree beside the induction proof.\n");

    printf("=======================================================\n");

    printf("\n");
    printf("--------------- SELECT AN ALGORITHM ----------------\n");

    printf("  1. Factorial (n!)\n");
    printf("  2. Fibonacci\n");
    printf("  3. Sum of N Natural Numbers\n");
    printf("  4. Power Function (x^n)\n");
    printf("  0. Exit\n");

    printf("-------------------------------------------------------\n");
}

int main(void)
{
    int choice;

    while (1)
    {
        showMenu();
        choice = readInteger("Choose an option: ", 0, 4);

        if (choice == 0)
        {
            printf("\nThank you for using Recursion Visualizer!\n");
            break;
        }

        if (choice < 0)
        {
            break;
        }

        runSelectedAlgorithm((Algorithm)choice);
    }

    return 0;
}


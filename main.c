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

/* ================================================================
   SHARED DATA AND FUNCTION DECLARATIONS
   All team members use these common definitions.
   ================================================================ */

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
void printTwoPanels(Algorithm algorithm, int first, int second,
                    long long result, const Proof *proof);
void runSelectedAlgorithm(Algorithm algorithm);
void showMenu(void);
int readInteger(const char *prompt, int minimum, int maximum);
const char *algorithmName(Algorithm algorithm);


int main(void)
{
  
  return 0;
}

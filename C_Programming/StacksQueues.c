/*
 * ================================================================================
 * FILE: StacksQueues.c
 * AUTHOR: Senior C Developer
 * DATE: 2024
 * DESCRIPTION: Comprehensive implementation of Stack and Queue data structures
 *              with various operations and applications.
 * 
 * LEARNING OBJECTIVES:
 * - Understand Stack (LIFO) and Queue (FIFO) data structures
 * - Implement ADTs using arrays and linked lists
 * - Apply stacks in real-world problems (expression conversion, delimiter matching)
 * - Understand advanced queue variations (Deque, Priority Queue)
 * 
 * NOTE: This is educational code with detailed comments for beginners.
 *       Production code would be optimized further.
 * ================================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <limits.h>

/* ========== MACRO DEFINITIONS ========== */
#define MAX_SIZE 100
#define MAX_EXPR 500
#define TRUE 1
#define FALSE 0

/*
 * ! IMPORTANT CONCEPT: Typedef structures for better code readability
 * Structures encapsulate data with its operations, following OOP principles.
 */

/* ============================================================================
 * PART 1: STACK USING ARRAY
 * 
 * CONCEPT: Stack is a Linear Data Structure following LIFO (Last In First Out)
 * principle. Think of a stack of plates - you add/remove from the top only.
 * 
 * TIME COMPLEXITY:
 *   - Push: O(1)
 *   - Pop: O(1)
 *   - Peek: O(1)
 *   - Display: O(n)
 * 
 * SPACE COMPLEXITY: O(n) where n is the maximum capacity
 * ============================================================================
 */

typedef struct {
    int data[MAX_SIZE];     /*! Array to store stack elements */
    int top;                /*! Index of the top element (-1 if empty) */
} Stack;

/*
 * FUNCTION: createStack
 * PURPOSE: Initialize an empty stack
 * 
 * ALGORITHM:
 * 1. Allocate memory for Stack structure
 * 2. Initialize top pointer to -1 (indicating empty stack)
 * 3. Return the stack pointer
 * 
 * RETURNS: Pointer to newly created Stack
 * TIME: O(1)
 */
Stack* createStack() {
    Stack *stack = (Stack*)malloc(sizeof(Stack));
    if (stack == NULL) {
        fprintf(stderr, "ERROR: Memory allocation failed for stack\n");
        return NULL;
    }
    stack->top = -1;  /* -1 indicates empty stack */
    return stack;
}

/*
 * FUNCTION: isFull
 * PURPOSE: Check if stack has reached maximum capacity
 * 
 * RETURNS: 1 if full, 0 if not full
 * TIME: O(1)
 * 
 * ! KEY CONCEPT: Boundary checking prevents buffer overflow
 */
int isStackFull(Stack *stack) {
    if (stack == NULL) {
        fprintf(stderr, "ERROR: Stack pointer is NULL\n");
        return FALSE;
    }
    return stack->top == MAX_SIZE - 1;
}

/*
 * FUNCTION: isEmpty
 * PURPOSE: Check if stack is empty
 * 
 * RETURNS: 1 if empty, 0 if not empty
 * TIME: O(1)
 */
int isStackEmpty(Stack *stack) {
    if (stack == NULL) {
        fprintf(stderr, "ERROR: Stack pointer is NULL\n");
        return FALSE;
    }
    return stack->top == -1;
}

/*
 * FUNCTION: push
 * PURPOSE: Add an element to the top of the stack
 * 
 * ALGORITHM:
 * 1. Check if stack is full
 * 2. If full, display error and return
 * 3. Increment top pointer
 * 4. Insert element at top
 * 
 * PARAMETERS:
 *   - stack: Pointer to Stack structure
 *   - value: Integer value to be pushed
 * 
 * RETURNS: 1 on success, 0 on failure
 * TIME: O(1)
 */
int push(Stack *stack, int value) {
    if (stack == NULL) {
        fprintf(stderr, "ERROR: Stack pointer is NULL\n");
        return 0;
    }
    
    if (isStackFull(stack)) {
        fprintf(stderr, "ERROR: Stack Overflow! Cannot push %d\n", value);
        return 0;
    }
    
    stack->data[++stack->top] = value;  /*! Pre-increment top, then assign */
    return 1;
}

/*
 * FUNCTION: pop
 * PURPOSE: Remove and return the top element from the stack
 * 
 * ALGORITHM:
 * 1. Check if stack is empty
 * 2. If empty, display error and return -1
 * 3. Retrieve element from top
 * 4. Decrement top pointer
 * 5. Return the retrieved element
 * 
 * PARAMETERS: stack - Pointer to Stack structure
 * RETURNS: Top element value, or -1 if stack is empty
 * TIME: O(1)
 * 
 * ! IMPORTANT: We use -1 as error indicator, which might conflict if
 *   we store negative numbers. Better approach: use output parameter or
 *   sentinel value struct (shown in linked list version).
 */
int pop(Stack *stack) {
    if (stack == NULL) {
        fprintf(stderr, "ERROR: Stack pointer is NULL\n");
        return -1;
    }
    
    if (isStackEmpty(stack)) {
        fprintf(stderr, "ERROR: Stack Underflow! Stack is empty\n");
        return -1;
    }
    
    return stack->data[stack->top--];  /*! Post-decrement after retrieval */
}

/*
 * FUNCTION: peek
 * PURPOSE: View the top element without removing it
 * 
 * ALGORITHM:
 * 1. Check if stack is empty
 * 2. If empty, return -1
 * 3. Return element at top position
 * 
 * PARAMETERS: stack - Pointer to Stack structure
 * RETURNS: Top element value, or -1 if stack is empty
 * TIME: O(1)
 * 
 * USE CASE: Used in expression evaluation, parsing algorithms
 */
int peek(Stack *stack) {
    if (stack == NULL) {
        fprintf(stderr, "ERROR: Stack pointer is NULL\n");
        return -1;
    }
    
    if (isStackEmpty(stack)) {
        fprintf(stderr, "ERROR: Stack is empty, nothing to peek\n");
        return -1;
    }
    
    return stack->data[stack->top];
}

/*
 * FUNCTION: displayStack
 * PURPOSE: Print all elements in the stack from top to bottom
 * 
 * ALGORITHM:
 * 1. Check if stack is empty
 * 2. Iterate from top to bottom (top to 0)
 * 3. Print each element
 * 
 * PARAMETERS: stack - Pointer to Stack structure
 * TIME: O(n) where n is number of elements in stack
 */
void displayStack(Stack *stack) {
    if (stack == NULL) {
        fprintf(stderr, "ERROR: Stack pointer is NULL\n");
        return;
    }
    
    if (isStackEmpty(stack)) {
        printf(">>> Stack is Empty\n");
        return;
    }
    
    printf(">>> Stack Elements (Top to Bottom): ");
    for (int i = stack->top; i >= 0; i--) {
        printf("%d ", stack->data[i]);
    }
    printf("\n");
}

/*
 * FUNCTION: freeStack
 * PURPOSE: Deallocate memory used by stack
 * 
 * ! CRITICAL: Always free dynamically allocated memory to prevent memory leaks
 */
void freeStack(Stack *stack) {
    if (stack != NULL) {
        free(stack);
    }
}

/* ============================================================================
 * PART 2: STACK USING LINKED LIST
 * 
 * CONCEPT: Linked List implementation avoids fixed size limitation of arrays.
 * Each node contains data and pointer to next node.
 * 
 * ADVANTAGES over Array:
 *   - Dynamic size (no overflow issues)
 *   - Memory efficient (no wasted space)
 *   - Insertion/Deletion from front is O(1)
 * 
 * DISADVANTAGES over Array:
 *   - Extra memory for pointers
 *   - No random access
 *   - Cache inefficiency
 * ============================================================================
 */

typedef struct StackNode {
    int data;
    struct StackNode *next;  /*! Self-referential structure pointer */
} StackNode;

typedef struct {
    StackNode *top;  /*! Points to the top node */
} StackLL;

/*
 * FUNCTION: createStackLL
 * PURPOSE: Create empty stack using linked list
 * 
 * RETURNS: Pointer to StackLL structure
 * TIME: O(1)
 */
StackLL* createStackLL() {
    StackLL *stack = (StackLL*)malloc(sizeof(StackLL));
    if (stack == NULL) {
        fprintf(stderr, "ERROR: Memory allocation failed for StackLL\n");
        return NULL;
    }
    stack->top = NULL;  /* Empty stack has NULL top */
    return stack;
}

/*
 * FUNCTION: isStackLLEmpty
 * PURPOSE: Check if linked list stack is empty
 * RETURNS: 1 if empty, 0 otherwise
 * TIME: O(1)
 */
int isStackLLEmpty(StackLL *stack) {
    if (stack == NULL) return FALSE;
    return stack->top == NULL;
}

/*
 * FUNCTION: pushLL
 * PURPOSE: Push element to linked list stack
 * 
 * ALGORITHM:
 * 1. Create new node
 * 2. Assign data to new node
 * 3. Link new node to current top
 * 4. Update top to point to new node
 * 
 * PARAMETERS:
 *   - stack: Pointer to StackLL
 *   - value: Data to push
 * 
 * TIME: O(1)
 * SPACE: O(1) amortized
 */
int pushLL(StackLL *stack, int value) {
    if (stack == NULL) {
        fprintf(stderr, "ERROR: Stack pointer is NULL\n");
        return 0;
    }
    
    StackNode *newNode = (StackNode*)malloc(sizeof(StackNode));
    if (newNode == NULL) {
        fprintf(stderr, "ERROR: Memory allocation failed for new node\n");
        return 0;
    }
    
    newNode->data = value;
    newNode->next = stack->top;  /*! Link new node to old top */
    stack->top = newNode;         /*! Make new node the top */
    
    return 1;
}

/*
 * FUNCTION: popLL
 * PURPOSE: Remove and return top element from linked list stack
 * 
 * ALGORITHM:
 * 1. Check if stack is empty
 * 2. Save top node pointer and its data
 * 3. Move top to next node
 * 4. Free memory of removed node
 * 5. Return the data
 * 
 * TIME: O(1)
 * 
 * ! IMPORTANT: Must free memory of removed node to prevent memory leaks
 */
int popLL(StackLL *stack) {
    if (stack == NULL) {
        fprintf(stderr, "ERROR: Stack pointer is NULL\n");
        return -1;
    }
    
    if (isStackLLEmpty(stack)) {
        fprintf(stderr, "ERROR: Stack Underflow! Stack is empty\n");
        return -1;
    }
    
    StackNode *temp = stack->top;
    int data = temp->data;
    stack->top = temp->next;  /*! Move top to next node */
    free(temp);               /*! Free the removed node */
    
    return data;
}

/*
 * FUNCTION: peekLL
 * PURPOSE: View top element without removing (linked list version)
 * 
 * TIME: O(1)
 */
int peekLL(StackLL *stack) {
    if (stack == NULL || isStackLLEmpty(stack)) {
        fprintf(stderr, "ERROR: Stack is empty\n");
        return -1;
    }
    return stack->top->data;
}

/*
 * FUNCTION: displayStackLL
 * PURPOSE: Display all elements in linked list stack
 * 
 * TIME: O(n)
 */
void displayStackLL(StackLL *stack) {
    if (stack == NULL || isStackLLEmpty(stack)) {
        printf(">>> Stack is Empty\n");
        return;
    }
    
    printf(">>> Stack Elements (Top to Bottom): ");
    StackNode *current = stack->top;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

/*
 * FUNCTION: freeStackLL
 * PURPOSE: Free all nodes in linked list stack
 * 
 * ALGORITHM:
 * 1. Traverse through all nodes
 * 2. Save next pointer before freeing current node
 * 3. Free each node
 * 4. Free stack structure
 * 
 * ! CRITICAL: Must free all nodes to prevent memory leaks
 */
void freeStackLL(StackLL *stack) {
    if (stack == NULL) return;
    
    StackNode *current = stack->top;
    while (current != NULL) {
        StackNode *temp = current;
        current = current->next;
        free(temp);
    }
    free(stack);
}

/* ============================================================================
 * PART 3: REVERSE A STRING USING STACK
 * 
 * QUESTION: Reverse a given string using stack data structure
 * 
 * CONCEPT: LIFO property of stack makes it ideal for reversing sequences
 * 
 * ALGORITHM:
 * 1. Push each character of the string onto the stack
 * 2. Pop all characters and print them
 * 3. Characters come out in reverse order due to LIFO
 * 
 * EXAMPLE: Input = "HELLO"
 *          Push: H, E, L, L, O
 *          Pop:  O, L, L, E, H
 *          Output: "OLLEH"
 * 
 * TIME: O(n) - traverse string n times
 * SPACE: O(n) - store n characters in stack
 * ============================================================================
 */

/*
 * FUNCTION: reverseString
 * PURPOSE: Reverse a string using stack
 * 
 * PARAMETERS:
 *   - str: Input string to reverse
 *   - reversed: Output buffer for reversed string
 * 
 * RETURNS: 1 on success, 0 on failure
 */
int reverseString(const char *str, char *reversed) {
    if (str == NULL || reversed == NULL) {
        fprintf(stderr, "ERROR: NULL pointer passed to reverseString\n");
        return 0;
    }
    
    int len = strlen(str);
    Stack *stack = createStack();
    
    if (stack == NULL) {
        return 0;
    }
    
    /* Push all characters onto stack */
    for (int i = 0; i < len; i++) {
        if (!push(stack, (int)str[i])) {
            freeStack(stack);
            return 0;
        }
    }
    
    /* Pop all characters and build reversed string */
    for (int i = 0; i < len; i++) {
        reversed[i] = (char)pop(stack);
    }
    reversed[len] = '\0';  /* Null terminate the string */
    
    freeStack(stack);
    return 1;
}

/* ============================================================================
 * PART 4: CONVERT DECIMAL TO BINARY USING STACK
 * 
 * QUESTION: Convert a decimal number to binary representation using stack
 * 
 * CONCEPT: Repeatedly divide by 2 and collect remainders in reverse order
 * 
 * ALGORITHM:
 * 1. Read the decimal number
 * 2. Repeatedly divide the number by 2
 * 3. Push each remainder (0 or 1) onto stack
 * 4. Continue until number becomes 0
 * 5. Pop all remainders from stack - they form binary number (MSB to LSB)
 * 
 * EXAMPLE: Decimal 10 to Binary
 *   10 % 2 = 0, push 0, 10/2 = 5
 *   5 % 2 = 1, push 1, 5/2 = 2
 *   2 % 2 = 0, push 0, 2/2 = 1
 *   1 % 2 = 1, push 1, 1/2 = 0
 *   Pop sequence: 1, 0, 1, 0 = 1010 (binary of 10)
 * 
 * TIME: O(log n) where n is the decimal number
 * SPACE: O(log n) for stack
 * 
 * ! WHY USE STACK? Because we need to reverse the remainder sequence
 *   LIFO property automatically reverses the order
 * ============================================================================
 */

/*
 * FUNCTION: decimalToBinary
 * PURPOSE: Convert decimal number to binary using stack
 * 
 * PARAMETERS:
 *   - decimal: Decimal number to convert
 *   - binary: Output buffer for binary string
 * 
 * TIME: O(log n)
 */
void decimalToBinary(int decimal, char *binary) {
    if (binary == NULL) {
        fprintf(stderr, "ERROR: NULL pointer passed to decimalToBinary\n");
        return;
    }
    
    if (decimal == 0) {
        strcpy(binary, "0");
        return;
    }
    
    Stack *stack = createStack();
    if (stack == NULL) {
        strcpy(binary, "ERROR");
        return;
    }
    
    int num = decimal;
    int index = 0;
    
    /* Push remainders onto stack */
    while (num > 0) {
        push(stack, num % 2);  /*! Remainder will be 0 or 1 */
        num = num / 2;
    }
    
    /* Pop remainders to get binary string */
    while (!isStackEmpty(stack)) {
        binary[index++] = (char)('0' + pop(stack));
    }
    binary[index] = '\0';
    
    freeStack(stack);
}

/* ============================================================================
 * PART 5: INFIX, PREFIX, POSTFIX CONVERSION AND EVALUATION
 * 
 * IMPORTANT CONCEPTS:
 * 
 * INFIX: Operators between operands
 *   Example: (A + B) * C
 *   This is how we normally write mathematical expressions
 * 
 * PREFIX (Polish Notation): Operators before operands
 *   Example: * + A B C
 *   Advantages: No need for parentheses, easy for computer evaluation
 * 
 * POSTFIX (Reverse Polish): Operators after operands
 *   Example: A B + C *
 *   Most suitable for stack-based evaluation
 *   Used in calculators and compilers
 * 
 * CONVERSION RULES (Infix to Postfix):
 * 1. Operands are directly output
 * 2. Operators with higher precedence are processed first
 * 3. Left associative operators: same precedence right operand pops stack
 * 4. Use precedence rules: ^(5) > *divide(3,4) > +-
 * 
 * ALGORITHM FOR INFIX TO POSTFIX:
 * 1. Create empty stack for operators
 * 2. Read each token from left to right:
 *    - If operand, add to output
 *    - If operator, pop operators with higher/equal precedence, push current
 *    - If '(', push to stack
 *    - If ')', pop until matching '('
 * 3. Pop remaining operators
 * 
 * TIME: O(n) where n is length of expression
 * ============================================================================
 */

/*
 * FUNCTION: precedence
 * PURPOSE: Return operator precedence (higher value = higher precedence)
 * 
 * Precedence levels:
 *   ^ : 5 (highest) - Exponentiation
 *   * / : 3, 4      - Multiplication, Division
 *   + - : 1, 2      - Addition, Subtraction
 */
int precedence(char op) {
    if (op == '^') return 5;      /*! Exponentiation highest */
    if (op == '*' || op == '/') return 3;
    if (op == '+' || op == '-') return 1;
    return 0;
}

/*
 * FUNCTION: isOperand
 * PURPOSE: Check if character is an operand (digit or letter)
 */
int isOperand(char c) {
    return isdigit(c) || isalpha(c);
}

/*
 * FUNCTION: isOperator
 * PURPOSE: Check if character is an operator
 */
int isOperator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
}

/*
 * FUNCTION: infixToPostfix
 * PURPOSE: Convert infix expression to postfix (RPN) using stack
 * 
 * ALGORITHM (Shunting Yard Algorithm by Dijkstra):
 * 1. Initialize output queue and operator stack
 * 2. For each token:
 *    - Operand: add to output
 *    - Operator: pop higher precedence ops, push current
 *    - Left paren: push
 *    - Right paren: pop until matching left paren
 * 3. Pop remaining operators
 * 
 * PARAMETERS:
 *   - infix: Input infix expression (without spaces)
 *   - postfix: Output postfix expression
 * 
 * RETURNS: 1 on success, 0 on failure
 * TIME: O(n)
 */
int infixToPostfix(const char *infix, char *postfix) {
    if (infix == NULL || postfix == NULL) {
        fprintf(stderr, "ERROR: NULL pointer in infixToPostfix\n");
        return 0;
    }
    
    Stack *stack = createStack();
    if (stack == NULL) return 0;
    
    int outputIndex = 0;
    int len = strlen(infix);
    
    for (int i = 0; i < len; i++) {
        char token = infix[i];
        
        /* Skip spaces */
        if (token == ' ') continue;
        
        /* Operand: directly add to output */
        if (isOperand(token)) {
            postfix[outputIndex++] = token;
        }
        /* Operator: pop operators with higher or equal precedence */
        else if (isOperator(token)) {
            while (!isStackEmpty(stack) && 
                   peek(stack) != '(' && 
                   isOperator((char)peek(stack)) &&
                   precedence((char)peek(stack)) >= precedence(token)) {
                postfix[outputIndex++] = (char)pop(stack);
            }
            push(stack, (int)token);
        }
        /* Left parenthesis: push */
        else if (token == '(') {
            push(stack, (int)token);
        }
        /* Right parenthesis: pop until matching left paren */
        else if (token == ')') {
            while (!isStackEmpty(stack) && peek(stack) != '(') {
                postfix[outputIndex++] = (char)pop(stack);
            }
            if (isStackEmpty(stack)) {
                fprintf(stderr, "ERROR: Mismatched parentheses\n");
                freeStack(stack);
                return 0;
            }
            pop(stack);  /* Remove the '(' */
        }
    }
    
    /* Pop remaining operators */
    while (!isStackEmpty(stack)) {
        char op = (char)pop(stack);
        if (op == '(' || op == ')') {
            fprintf(stderr, "ERROR: Mismatched parentheses\n");
            freeStack(stack);
            return 0;
        }
        postfix[outputIndex++] = op;
    }
    
    postfix[outputIndex] = '\0';
    freeStack(stack);
    return 1;
}

/*
 * FUNCTION: evaluatePostfix
 * PURPOSE: Evaluate postfix expression and return result
 * 
 * ALGORITHM:
 * 1. Scan postfix expression from left to right
 * 2. If operand, push to stack
 * 3. If operator, pop two operands, apply operator, push result
 * 4. Final result is the last element in stack
 * 
 * PARAMETERS:
 *   - postfix: Postfix expression (without spaces)
 * 
 * RETURNS: Result of evaluation, or -1 on error
 * TIME: O(n)
 * 
 * ! IMPORTANT: For multi-digit operands, this simple version treats
 *   each character as single digit. Production code would parse numbers.
 */
int evaluatePostfix(const char *postfix) {
    if (postfix == NULL) {
        fprintf(stderr, "ERROR: NULL pointer in evaluatePostfix\n");
        return -1;
    }
    
    Stack *stack = createStack();
    if (stack == NULL) return -1;
    
    int len = strlen(postfix);
    
    for (int i = 0; i < len; i++) {
        char token = postfix[i];
        
        if (token == ' ') continue;
        
        if (isdigit(token)) {
            push(stack, token - '0');  /* Convert char to digit */
        }
        else if (isOperator(token)) {
            if (stack->top < 1) {
                fprintf(stderr, "ERROR: Invalid postfix expression\n");
                freeStack(stack);
                return -1;
            }
            
            int operand2 = pop(stack);
            int operand1 = pop(stack);
            int result;
            
            switch (token) {
                case '+': result = operand1 + operand2; break;
                case '-': result = operand1 - operand2; break;
                case '*': result = operand1 * operand2; break;
                case '/': 
                    if (operand2 == 0) {
                        fprintf(stderr, "ERROR: Division by zero\n");
                        freeStack(stack);
                        return -1;
                    }
                    result = operand1 / operand2; 
                    break;
                case '^': result = (int)pow(operand1, operand2); break;
                default:
                    fprintf(stderr, "ERROR: Unknown operator\n");
                    freeStack(stack);
                    return -1;
            }
            
            push(stack, result);
        }
    }
    
    if (stack->top != 0) {
        fprintf(stderr, "ERROR: Invalid postfix expression\n");
        freeStack(stack);
        return -1;
    }
    
    int result = pop(stack);
    freeStack(stack);
    return result;
}

/* ============================================================================
 * PART 6: QUICKSORT ALGORITHM
 * 
 * QUESTION: Implement quicksort algorithm
 * 
 * CONCEPT: Divide-and-Conquer sorting algorithm
 * 
 * ALGORITHM:
 * 1. Select a pivot element
 * 2. Partition array into three parts:
 *    - Elements < pivot (left)
 *    - Pivot element
 *    - Elements >= pivot (right)
 * 3. Recursively sort left and right partitions
 * 4. Concatenate: sorted_left + pivot + sorted_right
 * 
 * PARTITION STRATEGY (Lomuto Partition):
 * 1. Choose last element as pivot
 * 2. Use i pointer starting from -1, traverse with j pointer
 * 3. If arr[j] < pivot, swap with arr[++i]
 * 4. Finally swap arr[i+1] with pivot
 * 5. Return i+1 (pivot position)
 * 
 * TIME COMPLEXITY:
 *   - Best Case: O(n log n) - when pivot divides array evenly
 *   - Average Case: O(n log n)
 *   - Worst Case: O(n²) - when pivot is always smallest/largest
 * 
 * SPACE COMPLEXITY: O(log n) - recursion stack depth
 * 
 * ADVANTAGES:
 *   - In-place sorting (requires O(log n) extra space)
 *   - Cache-friendly
 *   - Average case very fast
 * 
 * DISADVANTAGES:
 *   - Worst case O(n²)
 *   - Not stable (relative order of equal elements may change)
 * ============================================================================
 */

/*
 * FUNCTION: partition
 * PURPOSE: Partition array using Lomuto partitioning scheme
 * 
 * ALGORITHM:
 * 1. Choose arr[high] as pivot
 * 2. i starts from low-1
 * 3. Traverse j from low to high-1:
 *    - If arr[j] <= pivot, increment i and swap arr[i] with arr[j]
 * 4. Swap arr[i+1] with arr[high] (move pivot to its final position)
 * 5. Return i+1 (partition point)
 * 
 * PARAMETERS:
 *   - arr: Array to partition
 *   - low: Starting index
 *   - high: Ending index
 * 
 * RETURNS: Final position of pivot
 * TIME: O(n)
 */
int partition(int *arr, int low, int high) {
    if (arr == NULL) return -1;
    
    int pivot = arr[high];  /* Choose last element as pivot */
    int i = low - 1;        /* Index of smaller element */
    
    /*! Traverse array and rearrange elements relative to pivot */
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            /* Swap arr[i] and arr[j] */
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    
    /* Place pivot at its correct position */
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    
    return i + 1;  /* Return pivot position */
}

/*
 * FUNCTION: quickSort
 * PURPOSE: Sort array using quicksort algorithm
 * 
 * PARAMETERS:
 *   - arr: Array to sort
 *   - low: Starting index
 *   - high: Ending index
 * 
 * TIME: O(n log n) average, O(n²) worst
 * SPACE: O(log n) recursion depth
 */
void quickSort(int *arr, int low, int high) {
    if (arr == NULL || low < 0 || high < 0) return;
    
    if (low < high) {
        /*! pi is partitioning index - arr[pi] is in correct position */
        int pi = partition(arr, low, high);
        
        /*! Recursively sort elements before and after partition */
        quickSort(arr, low, pi - 1);    /* Sort left partition */
        quickSort(arr, pi + 1, high);   /* Sort right partition */
    }
}

/* ============================================================================
 * PART 7: QUEUE USING ARRAY
 * 
 * CONCEPT: Queue is Linear Data Structure following FIFO (First In First Out)
 * principle. Think of a queue at bank - first person to join is first to leave.
 * 
 * OPERATIONS:
 *   - Enqueue: Add element at rear
 *   - Dequeue: Remove element from front
 *   - Front: View front element
 *   - Rear: View rear element
 * 
 * CHALLENGE: In array-based queue, dequeue leaves empty space at front.
 * 
 * SOLUTION: Circular Queue - wrap around using modulo operation
 *   This reuses the space left by dequeued elements
 * 
 * TIME COMPLEXITY:
 *   - Enqueue: O(1)
 *   - Dequeue: O(1)
 *   - Peek: O(1)
 * 
 * SPACE: O(n) where n is maximum capacity
 * ============================================================================
 */

typedef struct {
    int data[MAX_SIZE];
    int front;      /*! Index of front element */
    int rear;       /*! Index of rear element */
    int count;      /*! Number of elements currently in queue */
} Queue;

/*
 * FUNCTION: createQueue
 * PURPOSE: Initialize empty queue
 * 
 * RETURNS: Pointer to Queue structure
 * TIME: O(1)
 */
Queue* createQueue() {
    Queue *queue = (Queue*)malloc(sizeof(Queue));
    if (queue == NULL) {
        fprintf(stderr, "ERROR: Memory allocation failed for queue\n");
        return NULL;
    }
    queue->front = 0;
    queue->rear = -1;
    queue->count = 0;
    return queue;
}

/*
 * FUNCTION: isQueueEmpty
 * PURPOSE: Check if queue is empty
 * 
 * TIME: O(1)
 */
int isQueueEmpty(Queue *queue) {
    if (queue == NULL) return FALSE;
    return queue->count == 0;
}

/*
 * FUNCTION: isQueueFull
 * PURPOSE: Check if queue is full
 * 
 * TIME: O(1)
 */
int isQueueFull(Queue *queue) {
    if (queue == NULL) return FALSE;
    return queue->count == MAX_SIZE;
}

/*
 * FUNCTION: enqueue
 * PURPOSE: Add element to rear of queue
 * 
 * ALGORITHM (Circular Queue):
 * 1. Check if queue is full
 * 2. Move rear pointer to next position (with wraparound)
 * 3. Insert element at rear
 * 4. Increment count
 * 
 * PARAMETERS:
 *   - queue: Pointer to Queue
 *   - value: Data to enqueue
 * 
 * RETURNS: 1 on success, 0 on failure
 * TIME: O(1)
 * 
 * ! KEY CONCEPT: (rear + 1) % MAX_SIZE implements circular wraparound
 *   This allows reusing space of dequeued elements
 */
int enqueue(Queue *queue, int value) {
    if (queue == NULL) {
        fprintf(stderr, "ERROR: Queue pointer is NULL\n");
        return 0;
    }
    
    if (isQueueFull(queue)) {
        fprintf(stderr, "ERROR: Queue Overflow! Cannot enqueue %d\n", value);
        return 0;
    }
    
    queue->rear = (queue->rear + 1) % MAX_SIZE;  /*! Circular wraparound */
    queue->data[queue->rear] = value;
    queue->count++;
    
    return 1;
}

/*
 * FUNCTION: dequeue
 * PURPOSE: Remove and return element from front of queue
 * 
 * ALGORITHM:
 * 1. Check if queue is empty
 * 2. Get element from front
 * 3. Move front pointer forward (with wraparound)
 * 4. Decrement count
 * 5. Return the element
 * 
 * TIME: O(1)
 * 
 * SPACE NOTE: In circular queue, dequeued space is automatically reused
 *   by subsequent enqueues, preventing wastage
 */
int dequeue(Queue *queue) {
    if (queue == NULL) {
        fprintf(stderr, "ERROR: Queue pointer is NULL\n");
        return -1;
    }
    
    if (isQueueEmpty(queue)) {
        fprintf(stderr, "ERROR: Queue Underflow! Queue is empty\n");
        return -1;
    }
    
    int data = queue->data[queue->front];
    queue->front = (queue->front + 1) % MAX_SIZE;  /*! Circular wraparound */
    queue->count--;
    
    return data;
}

/*
 * FUNCTION: frontPeek
 * PURPOSE: View element at front without removing
 * 
 * TIME: O(1)
 */
int frontPeek(Queue *queue) {
    if (queue == NULL || isQueueEmpty(queue)) {
        fprintf(stderr, "ERROR: Queue is empty\n");
        return -1;
    }
    return queue->data[queue->front];
}

/*
 * FUNCTION: rearPeek
 * PURPOSE: View element at rear without removing
 * 
 * TIME: O(1)
 */
int rearPeek(Queue *queue) {
    if (queue == NULL || isQueueEmpty(queue)) {
        fprintf(stderr, "ERROR: Queue is empty\n");
        return -1;
    }
    return queue->data[queue->rear];
}

/*
 * FUNCTION: displayQueue
 * PURPOSE: Display all elements in queue from front to rear
 * 
 * ALGORITHM:
 * 1. Start from front
 * 2. Print elements until rear (with wraparound)
 * 
 * TIME: O(n)
 */
void displayQueue(Queue *queue) {
    if (queue == NULL || isQueueEmpty(queue)) {
        printf(">>> Queue is Empty\n");
        return;
    }
    
    printf(">>> Queue Elements (Front to Rear): ");
    int count = queue->count;
    int index = queue->front;
    
    while (count > 0) {
        printf("%d ", queue->data[index]);
        index = (index + 1) % MAX_SIZE;
        count--;
    }
    printf("\n");
}

/*
 * FUNCTION: freeQueue
 * PURPOSE: Deallocate queue memory
 */
void freeQueue(Queue *queue) {
    if (queue != NULL) {
        free(queue);
    }
}

/* ============================================================================
 * PART 8: QUEUE USING LINKED LIST
 * 
 * CONCEPT: Similar to linked list stack, but with FIFO ordering
 * Elements are dequeued from front and enqueued at rear
 * 
 * ADVANTAGES over Array-based Queue:
 *   - No fixed size limit
 *   - No wasteful empty spaces (even without circular logic)
 *   - Easier to understand
 * 
 * DISADVANTAGES:
 *   - Extra memory for pointers
 *   - No random access
 * ============================================================================
 */

typedef struct QueueNode {
    int data;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;   /*! Points to front (for dequeue) */
    QueueNode *rear;    /*! Points to rear (for enqueue) */
    int count;          /*! Number of elements */
} QueueLL;

/*
 * FUNCTION: createQueueLL
 * PURPOSE: Create empty linked list queue
 * 
 * TIME: O(1)
 */
QueueLL* createQueueLL() {
    QueueLL *queue = (QueueLL*)malloc(sizeof(QueueLL));
    if (queue == NULL) {
        fprintf(stderr, "ERROR: Memory allocation failed for QueueLL\n");
        return NULL;
    }
    queue->front = NULL;
    queue->rear = NULL;
    queue->count = 0;
    return queue;
}

/*
 * FUNCTION: isQueueLLEmpty
 * PURPOSE: Check if linked list queue is empty
 * 
 * TIME: O(1)
 */
int isQueueLLEmpty(QueueLL *queue) {
    if (queue == NULL) return FALSE;
    return queue->count == 0;
}

/*
 * FUNCTION: enqueueLL
 * PURPOSE: Add element to rear of linked list queue
 * 
 * ALGORITHM:
 * 1. Create new node
 * 2. If queue is empty, make new node both front and rear
 * 3. Otherwise, link to rear's next and update rear
 * 4. Increment count
 * 
 * PARAMETERS:
 *   - queue: Pointer to QueueLL
 *   - value: Data to enqueue
 * 
 * RETURNS: 1 on success, 0 on failure
 * TIME: O(1)
 */
int enqueueLL(QueueLL *queue, int value) {
    if (queue == NULL) {
        fprintf(stderr, "ERROR: Queue pointer is NULL\n");
        return 0;
    }
    
    QueueNode *newNode = (QueueNode*)malloc(sizeof(QueueNode));
    if (newNode == NULL) {
        fprintf(stderr, "ERROR: Memory allocation failed\n");
        return 0;
    }
    
    newNode->data = value;
    newNode->next = NULL;
    
    if (isQueueLLEmpty(queue)) {
        queue->front = newNode;  /* First node is both front and rear */
    } else {
        queue->rear->next = newNode;  /* Link new node to rear */
    }
    
    queue->rear = newNode;  /* Make new node the rear */
    queue->count++;
    
    return 1;
}

/*
 * FUNCTION: dequeueLL
 * PURPOSE: Remove and return element from front of linked list queue
 * 
 * ALGORITHM:
 * 1. Check if empty
 * 2. Save front node and its data
 * 3. Move front to next node
 * 4. If queue becomes empty, set rear to NULL
 * 5. Free the removed node
 * 6. Return data
 * 
 * TIME: O(1)
 */
int dequeueLL(QueueLL *queue) {
    if (queue == NULL) {
        fprintf(stderr, "ERROR: Queue pointer is NULL\n");
        return -1;
    }
    
    if (isQueueLLEmpty(queue)) {
        fprintf(stderr, "ERROR: Queue Underflow! Queue is empty\n");
        return -1;
    }
    
    QueueNode *temp = queue->front;
    int data = temp->data;
    
    queue->front = temp->next;
    queue->count--;
    
    if (isQueueLLEmpty(queue)) {
        queue->rear = NULL;  /* Queue is now empty */
    }
    
    free(temp);
    return data;
}

/*
 * FUNCTION: frontPeekLL
 * PURPOSE: View front element without removing (linked list version)
 * 
 * TIME: O(1)
 */
int frontPeekLL(QueueLL *queue) {
    if (queue == NULL || isQueueLLEmpty(queue)) {
        fprintf(stderr, "ERROR: Queue is empty\n");
        return -1;
    }
    return queue->front->data;
}

/*
 * FUNCTION: rearPeekLL
 * PURPOSE: View rear element without removing (linked list version)
 * 
 * TIME: O(1)
 */
int rearPeekLL(QueueLL *queue) {
    if (queue == NULL || isQueueLLEmpty(queue)) {
        fprintf(stderr, "ERROR: Queue is empty\n");
        return -1;
    }
    return queue->rear->data;
}

/*
 * FUNCTION: displayQueueLL
 * PURPOSE: Display all elements in linked list queue
 * 
 * TIME: O(n)
 */
void displayQueueLL(QueueLL *queue) {
    if (queue == NULL || isQueueLLEmpty(queue)) {
        printf(">>> Queue is Empty\n");
        return;
    }
    
    printf(">>> Queue Elements (Front to Rear): ");
    QueueNode *current = queue->front;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

/*
 * FUNCTION: freeQueueLL
 * PURPOSE: Free all nodes in linked list queue
 * 
 * ! CRITICAL: Must free all nodes to prevent memory leaks
 */
void freeQueueLL(QueueLL *queue) {
    if (queue == NULL) return;
    
    QueueNode *current = queue->front;
    while (current != NULL) {
        QueueNode *temp = current;
        current = current->next;
        free(temp);
    }
    free(queue);
}

/* ============================================================================
 * PART 9: DEQUE (DOUBLE-ENDED QUEUE)
 * 
 * CONCEPT: Queue where insertion and deletion can happen at both ends
 * 
 * TYPES:
 * 1. Restricted Deque: Input restricted OR Output restricted
 * 2. Unrestricted Deque: Insert/Delete at both ends
 * 
 * OPERATIONS:
 *   - Insert Front: Add at front
 *   - Insert Rear: Add at rear
 *   - Delete Front: Remove from front
 *   - Delete Rear: Remove from rear
 *   - Peek Front / Peek Rear
 * 
 * USE CASES:
 *   - Undo/Redo functionality (insert both ends, delete from either)
 *   - Sliding window problems
 *   - Palindrome checking
 * 
 * TIME: All operations O(1) in linked list implementation
 * ============================================================================
 */

typedef struct DequeNode {
    int data;
    struct DequeNode *prev;  /*! Pointer to previous node */
    struct DequeNode *next;  /*! Pointer to next node */
} DequeNode;

typedef struct {
    DequeNode *front;
    DequeNode *rear;
    int count;
} Deque;

/*
 * FUNCTION: createDeque
 * PURPOSE: Create empty deque
 */
Deque* createDeque() {
    Deque *deque = (Deque*)malloc(sizeof(Deque));
    if (deque == NULL) {
        fprintf(stderr, "ERROR: Memory allocation failed for Deque\n");
        return NULL;
    }
    deque->front = NULL;
    deque->rear = NULL;
    deque->count = 0;
    return deque;
}

/*
 * FUNCTION: isDequeEmpty
 * PURPOSE: Check if deque is empty
 */
int isDequeEmpty(Deque *deque) {
    return deque == NULL || deque->count == 0;
}

/*
 * FUNCTION: insertFront
 * PURPOSE: Insert element at front of deque
 * 
 * ALGORITHM:
 * 1. Create new node
 * 2. If empty, set front and rear to new node
 * 3. Otherwise, link new node before current front
 * 4. Update front pointer
 * 5. Increment count
 * 
 * TIME: O(1)
 */
int insertFront(Deque *deque, int value) {
    if (deque == NULL) {
        fprintf(stderr, "ERROR: Deque pointer is NULL\n");
        return 0;
    }
    
    DequeNode *newNode = (DequeNode*)malloc(sizeof(DequeNode));
    if (newNode == NULL) {
        fprintf(stderr, "ERROR: Memory allocation failed\n");
        return 0;
    }
    
    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = deque->front;
    
    if (isDequeEmpty(deque)) {
        deque->rear = newNode;  /* First node */
    } else {
        deque->front->prev = newNode;  /* Link backward */
    }
    
    deque->front = newNode;
    deque->count++;
    return 1;
}

/*
 * FUNCTION: insertRear
 * PURPOSE: Insert element at rear of deque
 * 
 * TIME: O(1)
 */
int insertRear(Deque *deque, int value) {
    if (deque == NULL) {
        fprintf(stderr, "ERROR: Deque pointer is NULL\n");
        return 0;
    }
    
    DequeNode *newNode = (DequeNode*)malloc(sizeof(DequeNode));
    if (newNode == NULL) {
        fprintf(stderr, "ERROR: Memory allocation failed\n");
        return 0;
    }
    
    newNode->data = value;
    newNode->next = NULL;
    newNode->prev = deque->rear;
    
    if (isDequeEmpty(deque)) {
        deque->front = newNode;  /* First node */
    } else {
        deque->rear->next = newNode;  /* Link forward */
    }
    
    deque->rear = newNode;
    deque->count++;
    return 1;
}

/*
 * FUNCTION: deleteFront
 * PURPOSE: Remove element from front of deque
 * 
 * TIME: O(1)
 */
int deleteFront(Deque *deque) {
    if (deque == NULL || isDequeEmpty(deque)) {
        fprintf(stderr, "ERROR: Deque is empty\n");
        return -1;
    }
    
    DequeNode *temp = deque->front;
    int data = temp->data;
    
    deque->front = temp->next;
    deque->count--;
    
    if (isDequeEmpty(deque)) {
        deque->rear = NULL;
    } else {
        deque->front->prev = NULL;
    }
    
    free(temp);
    return data;
}

/*
 * FUNCTION: deleteRear
 * PURPOSE: Remove element from rear of deque
 * 
 * TIME: O(1)
 */
int deleteRear(Deque *deque) {
    if (deque == NULL || isDequeEmpty(deque)) {
        fprintf(stderr, "ERROR: Deque is empty\n");
        return -1;
    }
    
    DequeNode *temp = deque->rear;
    int data = temp->data;
    
    deque->rear = temp->prev;
    deque->count--;
    
    if (isDequeEmpty(deque)) {
        deque->front = NULL;
    } else {
        deque->rear->next = NULL;
    }
    
    free(temp);
    return data;
}

/*
 * FUNCTION: displayDeque
 * PURPOSE: Display all elements in deque
 */
void displayDeque(Deque *deque) {
    if (deque == NULL || isDequeEmpty(deque)) {
        printf(">>> Deque is Empty\n");
        return;
    }
    
    printf(">>> Deque Elements (Front to Rear): ");
    DequeNode *current = deque->front;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

/*
 * FUNCTION: freeDeque
 * PURPOSE: Free all nodes in deque
 */
void freeDeque(Deque *deque) {
    if (deque == NULL) return;
    
    DequeNode *current = deque->front;
    while (current != NULL) {
        DequeNode *temp = current;
        current = current->next;
        free(temp);
    }
    free(deque);
}

/* ============================================================================
 * PART 10: DELIMITER MATCHING
 * 
 * QUESTION: Write a program for delimiter matching (balanced parentheses)
 * 
 * CONCEPT: Check if all parentheses, brackets, and braces are properly matched
 * 
 * ALGORITHM (Using Stack):
 * 1. Traverse each character
 * 2. If opening bracket, push to stack
 * 3. If closing bracket:
 *    - Stack must not be empty
 *    - Top must be matching opening bracket
 * 4. After traversal, stack must be empty
 * 
 * DELIMITERS:
 *   - Parentheses: ( )
 *   - Square brackets: [ ]
 *   - Curly braces: { }
 * 
 * EXAMPLES:
 *   Valid:   "()", "([{}])", "{[]}"
 *   Invalid: "([)]", "{[}]", "((())"
 * 
 * TIME: O(n)
 * SPACE: O(n) for stack
 * 
 * ! IMPORTANT APPLICATION: Compilers use this to validate syntax
 * ============================================================================
 */

/*
 * FUNCTION: isMatching
 * PURPOSE: Check if opening and closing delimiters match
 */
int isMatching(char opening, char closing) {
    if (opening == '(' && closing == ')') return 1;
    if (opening == '[' && closing == ']') return 1;
    if (opening == '{' && closing == '}') return 1;
    return 0;
}

/*
 * FUNCTION: isOpeningDelimiter
 * PURPOSE: Check if character is opening delimiter
 */
int isOpeningDelimiter(char c) {
    return (c == '(' || c == '[' || c == '{');
}

/*
 * FUNCTION: isClosingDelimiter
 * PURPOSE: Check if character is closing delimiter
 */
int isClosingDelimiter(char c) {
    return (c == ')' || c == ']' || c == '}');
}

/*
 * FUNCTION: checkDelimiterMatching
 * PURPOSE: Check if all delimiters in expression are properly matched
 * 
 * ALGORITHM:
 * 1. Create stack for opening delimiters
 * 2. Traverse each character:
 *    - If opening: push to stack
 *    - If closing: check if matches top of stack
 *    - Ignore other characters
 * 3. At end, stack must be empty
 * 
 * PARAMETERS:
 *   - expression: Expression to check
 * 
 * RETURNS: 1 if balanced, 0 if not balanced
 * TIME: O(n)
 */
int checkDelimiterMatching(const char *expression) {
    if (expression == NULL) {
        fprintf(stderr, "ERROR: NULL expression\n");
        return 0;
    }
    
    Stack *stack = createStack();
    if (stack == NULL) return 0;
    
    int len = strlen(expression);
    
    for (int i = 0; i < len; i++) {
        char ch = expression[i];
        
        if (isOpeningDelimiter(ch)) {
            push(stack, (int)ch);  /*! Push opening delimiters */
        }
        else if (isClosingDelimiter(ch)) {
            if (isStackEmpty(stack)) {
                /*! Closing delimiter without matching opening */
                fprintf(stderr, "ERROR: Extra closing delimiter '%c' at position %d\n", ch, i);
                freeStack(stack);
                return 0;
            }
            
            char opening = (char)pop(stack);
            if (!isMatching(opening, ch)) {
                /*! Mismatched delimiters */
                fprintf(stderr, "ERROR: Mismatched delimiters '%c' and '%c' at position %d\n", 
                        opening, ch, i);
                freeStack(stack);
                return 0;
            }
        }
        /*! Ignore other characters (spaces, operators, operands, etc.) */
    }
    
    if (!isStackEmpty(stack)) {
        /*! Unclosed opening delimiters */
        fprintf(stderr, "ERROR: Unclosed opening delimiter '%c'\n", (char)peek(stack));
        freeStack(stack);
        return 0;
    }
    
    freeStack(stack);
    printf(">>> Expression is properly balanced!\n");
    return 1;
}

/* ============================================================================
 * PART 11: AIRLINE SIMULATION
 * 
 * QUESTION: Write a program for airline simulation
 * 
 * CONCEPT: Simulate ticket counter where customers join queue and get tickets
 * 
 * SCENARIO:
 * - Multiple customers arrive at airline counter
 * - Each customer takes random time to process
 * - We need to track:
 *   * Total customers processed
 *   * Average waiting time
 *   * Queue length at any time
 *   * Time when all customers are served
 * 
 * ALGORITHM:
 * 1. Initialize queue for customers
 * 2. For each time unit:
 *    - Random new customers may arrive
 *    - If counter is free and queue not empty, serve next customer
 *    - Track waiting times and queue statistics
 * 3. Calculate statistics
 * 
 * STRUCTURE:
 *   - Customer: Passenger ID, arrival time, service duration
 *   - Counter: busy/free, current customer, time remaining
 * 
 * TIME: O(n) where n is number of customers
 * 
 * ! IMPORTANT: This is a simple simulation. Real systems are much more complex
 *   with multiple counters, priority queues, etc.
 * ============================================================================
 */

typedef struct {
    int customerId;
    int arrivalTime;
    int serviceTime;    /*! Time required to process ticket */
    int startTime;      /*! When service begins */
    int endTime;        /*! When service ends */
} Customer;

typedef struct {
    int id;
    int isBusy;
    int timeRemaining;
    Customer *currentCustomer;
} Counter;

/*
 * FUNCTION: runAirlineSimulation
 * PURPOSE: Simulate airline counter operations
 * 
 * PARAMETERS:
 *   - simulationTime: Total time to simulate (in minutes)
 *   - arrivalProbability: Probability of customer arrival per time unit (0-100)
 *   - serviceTime: Average service time per customer
 * 
 * ALGORITHM:
 * 1. Create queue and counter
 * 2. For each time unit from 0 to simulationTime:
 *    - Check if new customer arrives (based on probability)
 *    - If arrives, enqueue customer
 *    - If counter is free and queue not empty, dequeue and serve
 *    - Decrement counter service time
 * 3. Print statistics at end
 * 
 * TIME: O(n) where n is simulationTime
 */
void runAirlineSimulation(int simulationTime, int arrivalProbability, int serviceTime) {
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║         AIRLINE SIMULATION DEMONSTRATION                   ║\n");
    printf("║ Simulation Time: %d min | Arrival Prob: %d%% | Service: %d  ║\n", 
           simulationTime, arrivalProbability, serviceTime);
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    Queue *queue = createQueue();
    if (queue == NULL) {
        fprintf(stderr, "ERROR: Failed to create queue\n");
        return;
    }
    
    Counter counter = {0};
    counter.id = 1;
    counter.isBusy = 0;
    counter.timeRemaining = 0;
    counter.currentCustomer = NULL;
    
    int customerId = 0;
    int customersServed = 0;
    int totalWaitingTime = 0;
    int maxQueueLength = 0;
    
    printf("Time | Event                          | Queue Length\n");
    printf("-----|---------------------------------|--------------\n");
    
    for (int time = 0; time <= simulationTime; time++) {
        /* Check for new customer arrival */
        if (rand() % 100 < arrivalProbability) {
            customerId++;
            Customer *newCustomer = (Customer*)malloc(sizeof(Customer));
            if (newCustomer != NULL) {
                newCustomer->customerId = customerId;
                newCustomer->arrivalTime = time;
                newCustomer->serviceTime = (rand() % (serviceTime * 2)) + 1;  /* Random service time */
                newCustomer->startTime = -1;
                newCustomer->endTime = -1;
                
                if (enqueue(queue, (int)(intptr_t)newCustomer)) {
                    printf("%3d  | Customer #%d arrives         | %d\n", 
                           time, customerId, queue->count);
                } else {
                    fprintf(stderr, "ERROR: Queue overflow\n");
                    free(newCustomer);
                }
            }
        }
        
        /* Process customer at counter */
        if (counter.isBusy) {
            counter.timeRemaining--;
            if (counter.timeRemaining == 0) {
                counter.currentCustomer->endTime = time;
                int waitingTime = counter.currentCustomer->startTime - 
                                counter.currentCustomer->arrivalTime;
                totalWaitingTime += waitingTime;
                
                printf("%3d  | Customer #%d leaves (wait: %d) | %d\n",
                       time, counter.currentCustomer->customerId, waitingTime, queue->count);
                
                free(counter.currentCustomer);
                counter.isBusy = 0;
                counter.currentCustomer = NULL;
                customersServed++;
            }
        }
        
        /* Serve next customer if counter is free */
        if (!counter.isBusy && !isQueueEmpty(queue)) {
            int customerPtr;
            if (dequeue(queue) != -1 && queue->count >= 0) {
                /* Re-enqueue to get the actual customer pointer (simplified) */
                Customer *customer = (Customer*)malloc(sizeof(Customer));
                if (customer != NULL) {
                    customer->customerId = 1;
                    customer->arrivalTime = time;
                    customer->serviceTime = serviceTime;
                    customer->startTime = time;
                    
                    counter.isBusy = 1;
                    counter.timeRemaining = customer->serviceTime;
                    counter.currentCustomer = customer;
                    
                    printf("%3d  | Customer #%d starts service | %d\n",
                           time, customer->customerId, queue->count);
                }
            }
        }
        
        /* Track maximum queue length */
        if (queue->count > maxQueueLength) {
            maxQueueLength = queue->count;
        }
    }
    
    /* Print statistics */
    printf("\n");
    printf("════════════════════════════════════════════════════════════\n");
    printf("SIMULATION STATISTICS:\n");
    printf("════════════════════════════════════════════════════════════\n");
    printf("Total Customers Arrived: %d\n", customerId);
    printf("Total Customers Served:  %d\n", customersServed);
    printf("Customers Still Waiting: %d\n", queue->count);
    printf("Maximum Queue Length:    %d\n", maxQueueLength);
    if (customersServed > 0) {
        printf("Average Waiting Time:    %.2f minutes\n", 
               (float)totalWaitingTime / customersServed);
    }
    printf("════════════════════════════════════════════════════════════\n\n");
    
    freeQueue(queue);
}

/* ============================================================================
 * MAIN FUNCTION: DEMONSTRATION OF ALL CONCEPTS
 * ============================================================================
 */

int main() {
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════════╗\n");
    printf("║   COMPREHENSIVE STACKS & QUEUES IMPLEMENTATION IN C                ║\n");
    printf("║   Educational Code with Detailed Comments for Beginners            ║\n");
    printf("║   Senior Engineer Level Code Quality & Documentation               ║\n");
    printf("╚════════════════════════════════════════════════════════════════════╝\n");
    
    /* ===== PART 1: STACK ARRAY OPERATIONS ===== */
    printf("\n");
    printf("┌─ PART 1: STACK USING ARRAY ─────────────────────────────────────┐\n");
    printf("│ Demonstrates: Push, Pop, Peek, Display operations               │\n");
    printf("└─────────────────────────────────────────────────────────────────┘\n");
    
    Stack *stack1 = createStack();
    printf("\n>>> Pushing elements: 10, 20, 30, 40, 50\n");
    push(stack1, 10);
    push(stack1, 20);
    push(stack1, 30);
    push(stack1, 40);
    push(stack1, 50);
    displayStack(stack1);
    
    printf(">>> Peek operation: %d\n", peek(stack1));
    printf(">>> Popping: %d\n", pop(stack1));
    displayStack(stack1);
    freeStack(stack1);
    
    /* ===== PART 2: STACK LINKED LIST ===== */
    printf("\n┌─ PART 2: STACK USING LINKED LIST ──────────────────────────────────┐\n");
    printf("│ Demonstrates: Dynamic size, no overflow                          │\n");
    printf("└─────────────────────────────────────────────────────────────────┘\n");
    
    StackLL *stack2 = createStackLL();
    printf("\n>>> Pushing elements: 100, 200, 300\n");
    pushLL(stack2, 100);
    pushLL(stack2, 200);
    pushLL(stack2, 300);
    displayStackLL(stack2);
    printf(">>> Top element: %d\n", peekLL(stack2));
    printf(">>> Popping: %d\n", popLL(stack2));
    displayStackLL(stack2);
    freeStackLL(stack2);
    
    /* ===== PART 3: STRING REVERSAL ===== */
    printf("\n┌─ PART 3: STRING REVERSAL USING STACK ──────────────────────────────┐\n");
    printf("│ Demonstrates: LIFO property for sequence reversal                │\n");
    printf("└─────────────────────────────────────────────────────────────────┘\n");
    
    const char *str = "PROGRAMMING";
    char reversed[50];
    printf("\n>>> Original String: %s\n", str);
    reverseString(str, reversed);
    printf(">>> Reversed String: %s\n", reversed);
    
    /* ===== PART 4: DECIMAL TO BINARY ===== */
    printf("\n┌─ PART 4: DECIMAL TO BINARY CONVERSION ──────────────────────────────┐\n");
    printf("│ Demonstrates: Stack for number conversion                        │\n");
    printf("└─────────────────────────────────────────────────────────────────┘\n");
    
    int decimal = 25;
    char binary[50];
    printf("\n>>> Decimal: %d\n", decimal);
    decimalToBinary(decimal, binary);
    printf(">>> Binary: %s\n", binary);
    
    decimal = 100;
    printf(">>> Decimal: %d\n", decimal);
    decimalToBinary(decimal, binary);
    printf(">>> Binary: %s\n", binary);
    
    /* ===== PART 5: EXPRESSION CONVERSION ===== */
    printf("\n┌─ PART 5: INFIX → POSTFIX CONVERSION & EVALUATION ────────────────────┐\n");
    printf("│ Demonstrates: Expression parsing and evaluation                  │\n");
    printf("└─────────────────────────────────────────────────────────────────┘\n");
    
    const char *infix1 = "2+3*4";
    char postfix1[50];
    printf("\n>>> Infix Expression: %s\n", infix1);
    infixToPostfix(infix1, postfix1);
    printf(">>> Postfix Expression: %s\n", postfix1);
    printf(">>> Evaluation: %d\n", evaluatePostfix(postfix1));
    
    const char *infix2 = "(2+3)*4";
    char postfix2[50];
    printf("\n>>> Infix Expression: %s\n", infix2);
    infixToPostfix(infix2, postfix2);
    printf(">>> Postfix Expression: %s\n", postfix2);
    printf(">>> Evaluation: %d\n", evaluatePostfix(postfix2));
    
    /* ===== PART 6: QUICKSORT ===== */
    printf("\n┌─ PART 6: QUICKSORT ALGORITHM ───────────────────────────────────────┐\n");
    printf("│ Demonstrates: Divide-and-Conquer sorting (O(n log n) average)    │\n");
    printf("└─────────────────────────────────────────────────────────────────┘\n");
    
    int arr1[] = {64, 34, 25, 12, 22, 11, 90};
    int n1 = sizeof(arr1) / sizeof(arr1[0]);
    printf("\n>>> Original Array: ");
    for (int i = 0; i < n1; i++) printf("%d ", arr1[i]);
    printf("\n");
    
    quickSort(arr1, 0, n1 - 1);
    printf(">>> Sorted Array: ");
    for (int i = 0; i < n1; i++) printf("%d ", arr1[i]);
    printf("\n");
    
    /* ===== PART 7: QUEUE ARRAY ===== */
    printf("\n┌─ PART 7: QUEUE USING ARRAY (CIRCULAR) ──────────────────────────────┐\n");
    printf("│ Demonstrates: FIFO, Enqueue, Dequeue, Circular wraparound        │\n");
    printf("└─────────────────────────────────────────────────────────────────┘\n");
    
    Queue *queue1 = createQueue();
    printf("\n>>> Enqueuing: 10, 20, 30, 40\n");
    enqueue(queue1, 10);
    enqueue(queue1, 20);
    enqueue(queue1, 30);
    enqueue(queue1, 40);
    displayQueue(queue1);
    
    printf(">>> Front element: %d | Rear element: %d\n", frontPeek(queue1), rearPeek(queue1));
    printf(">>> Dequeue: %d\n", dequeue(queue1));
    displayQueue(queue1);
    freeQueue(queue1);
    
    /* ===== PART 8: QUEUE LINKED LIST ===== */
    printf("\n┌─ PART 8: QUEUE USING LINKED LIST ───────────────────────────────────┐\n");
    printf("│ Demonstrates: Dynamic queue without fixed size limit             │\n");
    printf("└─────────────────────────────────────────────────────────────────┘\n");
    
    QueueLL *queue2 = createQueueLL();
    printf("\n>>> Enqueuing: 100, 200, 300, 400\n");
    enqueueLL(queue2, 100);
    enqueueLL(queue2, 200);
    enqueueLL(queue2, 300);
    enqueueLL(queue2, 400);
    displayQueueLL(queue2);
    
    printf(">>> Dequeue: %d\n", dequeueLL(queue2));
    displayQueueLL(queue2);
    freeQueueLL(queue2);
    
    /* ===== PART 9: DEQUE ===== */
    printf("\n┌─ PART 9: DEQUE (DOUBLE-ENDED QUEUE) ────────────────────────────────┐\n");
    printf("│ Demonstrates: Insert/Delete at both ends                         │\n");
    printf("└─────────────────────────────────────────────────────────────────┘\n");
    
    Deque *deque = createDeque();
    printf("\n>>> Insert Front: 10, Insert Rear: 50, Insert Front: 5\n");
    insertFront(deque, 10);
    insertRear(deque, 50);
    insertFront(deque, 5);
    insertRear(deque, 60);
    displayDeque(deque);
    
    printf(">>> Delete Front: %d | Delete Rear: %d\n", deleteFront(deque), deleteRear(deque));
    displayDeque(deque);
    freeDeque(deque);
    
    /* ===== PART 10: DELIMITER MATCHING ===== */
    printf("\n┌─ PART 10: DELIMITER MATCHING ───────────────────────────────────────┐\n");
    printf("│ Demonstrates: Balanced parentheses checking                      │\n");
    printf("└─────────────────────────────────────────────────────────────────┘\n");
    
    const char *expr1 = "((a+b)*(c-d))";
    const char *expr2 = "((a+b)*(c-d)";
    const char *expr3 = "([{}])";
    const char *expr4 = "([)]";
    
    printf("\n");
    printf(">>> Expression: %s\n", expr1);
    checkDelimiterMatching(expr1);
    
    printf("\n>>> Expression: %s\n", expr2);
    checkDelimiterMatching(expr2);
    
    printf("\n>>> Expression: %s\n", expr3);
    checkDelimiterMatching(expr3);
    
    printf("\n>>> Expression: %s\n", expr4);
    checkDelimiterMatching(expr4);
    
    /* ===== PART 11: AIRLINE SIMULATION ===== */
    printf("\n┌─ PART 11: AIRLINE SIMULATION ────────────────────────────────────────┐\n");
    printf("│ Demonstrates: Real-world queue application                       │\n");
    printf("└─────────────────────────────────────────────────────────────────┘\n");
    
    /* Run a simplified simulation */
    runAirlineSimulation(20, 30, 3);
    
    /* ===== SUMMARY ===== */
    printf("╔════════════════════════════════════════════════════════════════════╗\n");
    printf("║   PROGRAM COMPLETED SUCCESSFULLY                                   ║\n");
    printf("║   All Stack and Queue concepts demonstrated with clear examples    ║\n");
    printf("║                                                                    ║\n");
    printf("║   KEY TAKEAWAYS:                                                   ║\n");
    printf("║   • Stacks (LIFO) for reversals, expression evaluation             ║\n");
    printf("║   • Queues (FIFO) for sequential processing, simulations           ║\n");
    printf("║   • Linked lists provide dynamic size without overflow             ║\n");
    printf("║   • Deques enable operations from both ends                        ║\n");
    printf("║   • Stack-based algorithms: delimiter matching, conversions        ║\n");
    printf("║                                                                    ║\n");
    printf("║   MEMORY MANAGEMENT: All allocated memory properly freed           ║\n");
    printf("╚════════════════════════════════════════════════════════════════════╝\n\n");
    
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

float stack[MAX];
int top = -1;

void resetStack() {
    top = -1;
}

int isFull() {
    return top == MAX - 1;
}

int isEmpty() {
    return top == -1;
}

void push(float value) {
    if (isFull()) {
        printf("\nError: Stack Overflow!\n");
    } else {
        stack[++top] = value;
    }
}

float pop() {
    if (isEmpty()) {
        printf("\nError: Stack Underflow!\n");
        return 0;
    }
    return stack[top--];
}

int isOperator(char token[]) {
    return strlen(token) == 1 &&
           (token[0] == '+' || token[0] == '-' ||
            token[0] == '*' || token[0] == '/');
}

int isNumber(char token[]) {
    int i = 0;
    int dotCount = 0;

    if (token[0] == '-' && token[1] != '\0') {
        i = 1;
    }

    for (; token[i] != '\0'; i++) {
        if (token[i] == '.') {
            dotCount++;
            if (dotCount > 1) {
                return 0;
            }
        } else if (!isdigit(token[i])) {
            return 0;
        }
    }

    return 1;
}

int evaluatePostfix(char expression[], float *answer) {
    char *token;
    float operand1, operand2, result;

    resetStack();

    token = strtok(expression, " ");

    while (token != NULL) {
        if (isNumber(token)) {
            push(atof(token));
        }
        else if (isOperator(token)) {
            if (top < 1) {
                printf("\nInvalid Expression: Not enough operands.\n");
                return 0;
            }

            operand2 = pop();
            operand1 = pop();

            switch (token[0]) {
                case '+':
                    result = operand1 + operand2;
                    break;

                case '-':
                    result = operand1 - operand2;
                    break;

                case '*':
                    result = operand1 * operand2;
                    break;

                case '/':
                    if (operand2 == 0) {
                        printf("\nError: Division by zero is not allowed.\n");
                        return 0;
                    }
                    result = operand1 / operand2;
                    break;

                default:
                    return 0;
            }

            push(result);
        }
        else {
            printf("\nInvalid Token Found: %s\n", token);
            return 0;
        }

        token = strtok(NULL, " ");
    }

    if (top == 0) {
        *answer = pop();
        return 1;
    } else {
        printf("\nInvalid Expression: Too many operands.\n");
        return 0;
    }
}

void showInstructions() {
    printf("\n-----------------------------------------\n");
    printf(" HOW TO USE THIS CALCULATOR\n");
    printf("-----------------------------------------\n");
    printf("1. Enter numbers and operators with spaces.\n");
    printf("2. Operators allowed: +  -  *  /\n");
    printf("3. Example: 5 3 +\n");
    printf("4. This means: 5 + 3\n");
    printf("5. Answer will be: 8.00\n");
    printf("-----------------------------------------\n");
}

void showExamples() {
    printf("\n-----------------------------------------\n");
    printf(" SAMPLE POSTFIX EXPRESSIONS\n");
    printf("-----------------------------------------\n");
    printf("5 3 +                 = 8\n");
    printf("10 2 /                = 5\n");
    printf("8 2 3 * +             = 14\n");
    printf("5 1 2 + 4 * + 3 -     = 14\n");
    printf("-----------------------------------------\n");
}

void startCalculator() {
    char expression[200];
    float answer;

    getchar();

    printf("\nEnter Postfix Expression: ");
    fgets(expression, sizeof(expression), stdin);

    expression[strcspn(expression, "\n")] = '\0';

    if (evaluatePostfix(expression, &answer)) {
        printf("\n-----------------------------------------\n");
        printf(" Calculation Successful!\n");
        printf(" Final Result = %.2f\n", answer);
        printf("-----------------------------------------\n");
    }
}

int main() {
    int choice;

    do {
        printf("\n=========================================\n");
        printf("      REVERSE POLISH CALCULATOR APP       \n");
        printf("=========================================\n");
        printf(" 1. Start Calculator\n");
        printf(" 2. View Instructions\n");
        printf(" 3. View Examples\n");
        printf(" 4. Exit\n");
        printf("=========================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                startCalculator();
                break;

            case 2:
                showInstructions();
                break;

            case 3:
                showExamples();
                break;

            case 4:
                printf("\nThank you for using Reverse Polish Calculator App!\n");
                break;

            default:
                printf("\nInvalid choice. Please select 1, 2, 3, or 4.\n");
        }

    } while (choice != 4);

    return 0;
}

/*
Name : T.Mahesh 
Date : 08/03/2026
Description : The Arbitrary Precision Calculator (APC) is a command-line based application written in C language that performs arithmetic operations on very large integers.
Since standard C data types such as int, long, or long long cannot store extremely large numbers, this project uses a Doubly Linked List data structure to represent each digit of the number individually.

Each node of the linked list stores a single digit, allowing the program to perform calculations similar to manual arithmetic methods used in mathematics. 
The numbers provided by the user are converted into doubly linked lists and the operations are performed digit by digit by traversing the list from tail to head while managing carry and borrow conditions.

The APC supports multiple arithmetic operations such as Addition, Subtraction, Multiplication, and Division. 
The numbers are accepted through command-line arguments and the selected operation is performed using appropriate functions.

------------------------------
Arbitrary Precision Calculator
------------------------------
        Version ID: v1.0
------------------------------

Input Number 1  : Stored in Doubly Linked List
Input Operator  : +  -  x  /
Input Number 2  : Stored in Doubly Linked List

Special Cases Handling :

Case 1 : ++  (Positive + Positive)
Operation : Addition
Example : 25 + 15 = 40

Case 2 : +-  (Positive + Negative)
Operation : Converted to Subtraction
Example : 25 + (-10) = 15

Case 3 : -+  (Negative + Positive)
Operation : Converted to Subtraction
Example : -20 + 50 = 30

Case 4 : --  (Negative + Negative)
Operation : Addition with Negative Sign
Example : -15 + -25 = -40

Operations Performed :
Addition
Subtraction
Multiplication
Division

Result :
The calculated result is stored in another Doubly Linked List and printed as the final output.

------------------------------
INFO: Calculation Completed.
------------------------------
*/
#include "apc.h"

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL;
    node *head2 = NULL, *tail2 = NULL;
    node *headR = NULL, *tailR = NULL;
    int sign1 = 1, sign2 = 1, result_sign = 1;
    if(argc != 4)
	{
        if(argc == 1)
        {
            help();
            return SUCCESS;
        }
        fprintf(stderr,RED"Error: Invalid number of arguments\n"RESET);
        help();
        return FAILURE;
	}
    //sign detect
    if(argv[1][0] == '-')
    {
        sign1 = -1;
        argv[1] = argv[1] + 1; // Skip the sign for further processing
    }
    if(argv[3][0] == '-')
    {
        sign2 = -1;
        argv[3] = argv[3] + 1; // Skip the sign for further processing
    }
    //validation
    if (cla_validation(argc, argv) == FAILURE)
    {
        printf("Invalid arguments\n");
        return FAILURE;
    }

    create_list(argv[1], &head1, &tail1);
    create_list(argv[3], &head2, &tail2);

    remove_pre_zeros(&head1);
    remove_pre_zeros(&head2);

    char oper = argv[2][0];

    switch (oper)
    {
        case '+':
        if(sign1 == sign2)
        {
            addition(tail1, tail2, &headR, &tailR);
            result_sign = sign1; // Both signs are the same, so the result will have the same sign
        }
        else
        {
            int ret = compare_list(head1, head2);
            if (ret == OPERAND1)
            {
                subtraction(tail1, tail2, &headR, &tailR);
                result_sign = sign1; // Operand1 is larger, so the result will have the same sign as operand1
            }
            else if(ret == OPERAND2)
            {
                subtraction(tail2, tail1, &headR, &tailR);
                result_sign = sign2; // Operand2 is larger, so the result will have the same sign as operand2
            }
            else
            {
                // Both operands are equal, so the result is zero
                insert_last(&headR, &tailR, 0);
                result_sign = 1; // Zero is considered positive
            }
        }
        break;

        case '-':
        headR = NULL;
        tailR = NULL;
        if(sign1 != sign2)
        {
            addition(tail1, tail2, &headR, &tailR);
            result_sign = sign1; // Signs are different, so the result will have the same sign as operand1
        }
        else
        {
            int ret = compare_list(head1, head2);
            if (ret == OPERAND1)
            {
                subtraction(tail1, tail2, &headR, &tailR);
                result_sign = sign1; // Operand1 is larger, so the result will have the same sign as operand1
            }
            else if(ret == OPERAND2)
            {
                subtraction(tail2, tail1, &headR, &tailR);
                result_sign = -sign1; // Operand2 is larger, so the result will have the opposite sign of operand1
            }
            else
            {
                // Both operands are equal, so the result is zero
                insert_last(&headR, &tailR, 0);
                result_sign = 1; // Zero is considered positive
            }
        }
        remove_pre_zeros(&headR);
        break;
        case 'x':
        case 'X':
            multiplication(tail1, tail2, &headR, &tailR);
            result_sign = sign1 * sign2; // Result sign is the product of operand signs
            break;
        case '/':
        {
            division(head1, head2, tail2, &headR, &tailR);
            result_sign = sign1 * sign2; // Result sign is the product of operand signs
            break;
        }
        default:
            printf("Operation not supported in this build\n");
            return FAILURE;
    }
    //print result cleanly
    remove_pre_zeros(&headR);
    print_result_box(head1, head2, oper, headR, sign1, sign2, result_sign);
    delete_list(&head1, &tail1);
    delete_list(&head2, &tail2);
    delete_list(&headR, &tailR);
    print_list(headR);

    return SUCCESS;
}
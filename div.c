#include "apc.h"

void division(node *head1, node *head_OPR2, node *tail_OPR2, node **headR, node **tailR)
{
    if(head_OPR2 == NULL || (head_OPR2 == tail_OPR2 && head_OPR2->data == 0))
    {
        printf("Error: Division by zero is not allowed.\n");
        return;
    }
    node *head_OPR1 = NULL;   // Partial dividend head
    node *tail_OPR1 = NULL;  // Partial dividend tail
    node *head_SR = NULL;  // Subtraction result head
    node *tail_SR = NULL;  // Subtraction result tail

    node *temp_L1 = head1;

    /* If dividend < divisor → result = 0 */
    if (compare_list(head1, head_OPR2) == OPERAND2)
    {
        insert_last(headR, tailR, 0);
        return;
    }

    /* Process digit by digit (Long Division) */
    while (temp_L1)
    {
        /* Bring down next digit */
        insert_last(&head_OPR1, &tail_OPR1, temp_L1->data);
        remove_pre_zeros(&head_OPR1);

        int sub_count = 0;

        /* Subtract divisor until temp < divisor */
        while (compare_list(head_OPR1, head_OPR2) == OPERAND1 ||
               compare_list(head_OPR1, head_OPR2) == SAME)
        {
            head_SR = tail_SR = NULL;

            /* Perform subtraction */
            subtraction(tail_OPR1, tail_OPR2, &head_SR, &tail_SR);

            /* Delete old temp */
            delete_list(&head_OPR1, &tail_OPR1);

            /* Update temp with subtraction result */
            head_OPR1 = head_SR;
            tail_OPR1 = tail_SR;

            /* Remove leading zeros from subtraction result */
            remove_pre_zeros(&head_OPR1);

            head_SR = tail_SR = NULL;

            sub_count++;
        }

        /* Insert quotient digit */
        insert_last(headR, tailR, sub_count);

        temp_L1 = temp_L1->next;
    }

    /* Remove leading zeros in result */
    remove_pre_zeros(headR);

    /* Free temporary list */
    delete_list(&head_OPR1, &tail_OPR1);
}
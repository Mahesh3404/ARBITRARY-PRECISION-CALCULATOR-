#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1, *temp2 = tail2;

    node *headR1 = NULL, *tailR1 = NULL;  
    node *headR2 = NULL, *tailR2 = NULL;  

    // start accumulated result = 0
    //insert_first(&headR2, &tailR2, 0);

    int count = 0;

    while (temp2)
    {
        temp1 = tail1;
        headR1 = tailR1 = NULL;

        // shifting zeros (insert at FRONT)
        for (int i = 0; i < count; i++)
            insert_first(&headR1, &tailR1, 0);

        int digit = temp2->data;
        int carry = 0;

        // multiply each digit of operand1
        while (temp1)
        {
            int res = (temp1->data * digit) + carry;
            carry = res / 10;
            res = res % 10;

            // IMPORTANT: insert at FRONT to maintain order
            insert_first(&headR1, &tailR1, res);

            temp1 = temp1->prev;
        }

        if (carry)
            insert_first(&headR1, &tailR1, carry);

        // add partial result to accumulated
        addition(tailR1,tailR2, headR, tailR);

        // clear older lists
        delete_list(&headR1, &tailR1);
        delete_list(&headR2, &tailR2);

        headR2 = *headR;
        tailR2 = *tailR;

        *headR = *tailR = NULL;

        temp2 = temp2->prev;
        count++;
    }

    *headR = headR2;
    *tailR = tailR2;
}
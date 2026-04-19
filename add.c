#include "apc.h"

void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1 = tail1;
    node *temp2 = tail2;
    int carry = 0;

    *headR = *tailR = NULL;

    while (temp1!=NULL || temp2!=NULL || carry)
    {
        int d1=0, d2=0;

        if (temp1 != NULL)
        {
            d1 = temp1->data;
            temp1 = temp1->prev;
        }

        if (temp2 != NULL)
        {
            d2 = temp2->data;
            temp2 = temp2->prev;
        }
        int sum = d1 + d2 + carry;
        int digit = sum % 10;
        carry = sum / 10;
        insert_first(headR, tailR, digit);
    }
    if(carry!=0)
    {
        insert_first(headR, tailR, carry);
    }
}
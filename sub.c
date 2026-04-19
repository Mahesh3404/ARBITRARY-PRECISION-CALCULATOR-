#include "apc.h"

void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1 = tail1;
    node *temp2 = tail2;
    int borrow = 0;

    while (temp1 != NULL || temp2 != NULL || borrow)
    {
        int d1 = 0, d2 = 0;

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
        d1 = d1 - borrow;
        borrow = 0;
        if (d1 < d2)
        {
            d1 =d1+10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }
        int diff = d1 - d2;
        insert_first(headR, tailR, diff);
    }

}
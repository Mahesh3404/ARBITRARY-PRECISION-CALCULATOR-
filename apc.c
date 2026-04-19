#include "apc.h"
#include <ctype.h>
int help()
{
    printf("\n");

    printf(CYAN  "+--------------------------------------------------+\n" RESET);
    printf(CYAN  "|              APC CALCULATOR Usage                 |\n" RESET);
    printf(CYAN  "+--------------------------------------------------+\n" RESET);

    printf(WHITE "| Usage    : " RESET YELLOW "./APC <operand1> <operator> <operand2>\n" RESET);

    printf(WHITE "| Operators: " RESET);
    printf(GREEN "+  Addition\n" RESET);
    printf("             " GREEN "-  Subtraction\n" RESET);
    printf("             " GREEN "x  Multiplication\n" RESET);
    printf("             " GREEN "/  Division\n" RESET);

    printf(CYAN  "|--------------------------------------------------|\n" RESET);

    printf(WHITE "| Examples :\n" RESET);
    printf(YELLOW "|   ./APC 12345 + 67890\n" RESET);
    printf(YELLOW "|   ./APC 1000 - 250\n" RESET);
    printf(YELLOW "|   ./APC 433 x 420\n" RESET);
    printf(YELLOW "|   ./APC 100 / 5\n" RESET);

    printf(CYAN  "+--------------------------------------------------+\n\n" RESET);

    return SUCCESS;
}

/* Insert at last */
int insert_last(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));
    if (!new)
        return FAILURE;

    new->data = data;
    new->next = NULL;
    new->prev = *tail;

    if (*tail)
        (*tail)->next = new;
    else
        *head = new;

    *tail = new;
    return SUCCESS;
}

/* Insert at first */
int insert_first(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));
    if (!new)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if (*head)
        (*head)->prev = new;
    else
        *tail = new;

    *head = new;
    return SUCCESS;
}

/* Create list from string */
void create_list(char *opr, node **head, node **tail)
{
    while (*opr)
    {
        insert_last(head, tail, *opr - '0');
        opr++;
    }
}

/* Print list */
void print_list(node *head)
{
    while (head)
    {
        printf("%d", head->data);
        head = head->next;
    }
    printf("\n");
}

/* Remove leading zeros */
void remove_pre_zeros(node **head)
{
    while (*head && (*head)->data == 0 && (*head)->next)
    {
        node *temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }
}
void print_result_box(node *head1, node *head2, char oper, node *headR, int sign1, int sign2, int result_sign)
{
    printf(CYAN  "+--------------------------------------------------+\n" RESET);
    printf(CYAN  "|              APC CALCULATOR Usage                 |\n" RESET);
    printf(CYAN  "+--------------------------------------------------+\n" RESET);
    printf(WHITE "Operand1: " RESET);
    if (sign1 == -1)
        printf("-");
    print_list(head1);
    
    printf(WHITE "Operator: " RESET "%c\n", oper);
    
    printf(WHITE "Operand2: " RESET);
    if (sign2 == -1)
        printf("-");
    print_list(head2);
    
    printf(WHITE "Result: " RESET);
    if (result_sign == -1)
        printf("-");
    print_list(headR);
}


/* Get length */
int list_len(node *head)
{
    int count = 0;
    while (head)
    {
        count++;
        head = head->next;
    }
    return count;
}

/*
 * Free all nodes in a list and reset the head/tail pointers.  This helper is
 * used by multiplication to discard intermediate partial results.
 */
int delete_list(node **head, node **tail)
{
    node *cur = *head;
    while (cur)
    {
        node *next = cur->next;
        free(cur);
        cur = next;
    }
    *head = *tail = NULL;
    return SUCCESS;
}

/* Compare lists */
int compare_list(node *head1, node *head2)
{
    int len1 = list_len(head1);
    int len2 = list_len(head2);

    if (len1 > len2)
        return OPERAND1;
    if (len2 > len1)
        return OPERAND2;

    while (head1 && head2)
    {
        if (head1->data > head2->data)
            return OPERAND1;
        if (head2->data > head1->data)
            return OPERAND2;

        head1 = head1->next;
        head2 = head2->next;
    }
    return SAME;
}

/* CLA Validation */
int cla_validation(int argc, char *argv[])
{
    if (argc != 4)
        return FAILURE;

    if (!(argv[2][0] == '+' || argv[2][0] == '-' ||
          argv[2][0] == 'x' || argv[2][0] == 'X' ||
          argv[2][0] == '/'))
        return FAILURE;

    for (int i = 0; argv[1][i]; i++)
        if (!isdigit(argv[1][i]))
            return FAILURE;

    for (int i = 0; argv[3][i]; i++)
        if (!isdigit(argv[3][i]))
            return FAILURE;

    return SUCCESS;
}
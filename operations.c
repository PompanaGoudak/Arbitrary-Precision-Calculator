
#include "apc.h"

// Free complete linked list
static void free_list(Dlist **head, Dlist **tail)
{
    Dlist *temp = *head;

    while(temp != NULL)
    {
        Dlist *del = temp;
        temp = temp->next;
        free(del);
    }

    *head = NULL;
    *tail = NULL;
}

// Insert digit at beginning
static int insert_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if(new == NULL)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if(*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*head)->prev = new;
        *head = new;
    }

    return SUCCESS;
}

// Insert digit at end
static int insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if(new == NULL)
        return FAILURE;

    new->data = data;
    new->next = NULL;
    new->prev = *tail;

    if(*tail == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*tail)->next = new;
        *tail = new;
    }

    return SUCCESS;
}

// Remove leading zeros
static void remove_zeros(Dlist **head, Dlist **tail)
{
    while(*head != NULL && (*head)->data == 0 && *head != *tail)
    {
        Dlist *temp = *head;

        *head = temp->next;
        (*head)->prev = NULL;

        free(temp);
    }
}
// Validate command line arguments
int validate_CLA(int argc, char *argv[])
{
    int i;

    if(argc != 4)
        return FAILURE;

    // Validate first operand
    i = 0;

    if(argv[1][i] == '+' || argv[1][i] == '-')
        i++;

    if(argv[1][i] == '\0')
        return FAILURE;

    for(; argv[1][i] != '\0'; i++)
    {
        if(argv[1][i] < '0' || argv[1][i] > '9')
            return FAILURE;
    }

    // Validate operator
    if(strcmp(argv[2], "+") != 0 &&
       strcmp(argv[2], "-") != 0 &&
       strcmp(argv[2], "x") != 0 &&
       strcmp(argv[2], "/") != 0)
    {
        return FAILURE;
    }

    // Validate second operand
    i = 0;

    if(argv[3][i] == '+' || argv[3][i] == '-')
        i++;

    if(argv[3][i] == '\0')
        return FAILURE;

    for(; argv[3][i] != '\0'; i++)
    {
        if(argv[3][i] < '0' || argv[3][i] > '9')
            return FAILURE;
    }

    return SUCCESS;
}


// Convert operand into DLL
int convert_to_list(char *str, Dlist **head, Dlist **tail)
{
    int i;

    for(i = 0; str[i] != '\0'; i++)
    {
        Dlist *new = malloc(sizeof(Dlist));

        if(new == NULL)
        {
            free_list(head, tail);
            return FAILURE;
        }

        new->data = str[i] - '0';
        new->prev = *tail;
        new->next = NULL;

        if(*head == NULL)
        {
            *head = new;
            *tail = new;
        }
        else
        {
            (*tail)->next = new;
            *tail = new;
        }
    }

    remove_zeros(head, tail);

    return SUCCESS;
}

// Compare two numbers
// 1 means first is greater
// -1 means second is greater
// 0 means both are equal
static int compare(Dlist *head1, Dlist *head2)
{
    int count1 = 0, count2 = 0;

    Dlist *temp1 = head1;
    Dlist *temp2 = head2;

    while(temp1 != NULL)
    {
        count1++;
        temp1 = temp1->next;
    }

    while(temp2 != NULL)
    {
        count2++;
        temp2 = temp2->next;
    }

    if(count1 > count2)
        return 1;

    if(count1 < count2)
        return -1;

    temp1 = head1;
    temp2 = head2;

    while(temp1 != NULL)
    {
        if(temp1->data > temp2->data)
            return 1;

        if(temp1->data < temp2->data)
            return -1;

        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    return 0;
}

// Addition helper
static int add_abs(Dlist *tail1, Dlist *tail2,
                   Dlist **headR, Dlist **tailR)
{
    int sum, carry = 0;

    while(tail1 != NULL || tail2 != NULL || carry != 0)
    {
        sum = carry;

        if(tail1 != NULL)
        {
            sum += tail1->data;
            tail1 = tail1->prev;
        }

        if(tail2 != NULL)
        {
            sum += tail2->data;
            tail2 = tail2->prev;
        }

        carry = sum / 10;

        if(insert_first(headR, tailR, sum % 10) == FAILURE)
        {
            free_list(headR, tailR);
            return FAILURE;
        }
    }

    return SUCCESS;
}

// Subtraction helper
// First number must be greater than or equal to second
static int subtract_abs(Dlist *tail1, Dlist *tail2,
                        Dlist **headR, Dlist **tailR)
{
    int diff, borrow = 0;

    while(tail1 != NULL)
    {
        diff = tail1->data - borrow;

        if(tail2 != NULL)
        {
            diff -= tail2->data;
            tail2 = tail2->prev;
        }

        if(diff < 0)
        {
            diff += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        if(insert_first(headR, tailR, diff) == FAILURE)
        {
            free_list(headR, tailR);
            return FAILURE;
        }

        tail1 = tail1->prev;
    }

    remove_zeros(headR, tailR);

    return SUCCESS;
}

// ADDITION
int addition(Dlist *head1, Dlist *tail1,
             Dlist *head2, Dlist *tail2,
             Dlist **headR, Dlist **tailR)
{
    (void)head1;
    (void)head2;

    return add_abs(tail1, tail2, headR, tailR);
}

// SUBTRACTION
int subtraction(Dlist *head1, Dlist *tail1,
                Dlist *head2, Dlist *tail2,
                Dlist **headR, Dlist **tailR, int *sign)
{
    int result = compare(head1, head2);

    if(result == 0)
    {
        *sign = 1;

        if(insert_first(headR, tailR, 0) == FAILURE)
            return FAILURE;

        return SUCCESS;
    }

    if(result > 0)
    {
        *sign = 1;

        return subtract_abs(tail1, tail2, headR, tailR);
    }
    else
    {
        *sign = -1;

        return subtract_abs(tail2, tail1, headR, tailR);
    }
}

// Multiply one number by a single digit
static int multiply_digit(Dlist *tail1, int digit,
                          Dlist **headR, Dlist **tailR)
{
    int product, carry = 0;

    while(tail1 != NULL)
    {
        product = tail1->data * digit + carry;

        carry = product / 10;

        if(insert_first(headR, tailR, product % 10) == FAILURE)
        {
            free_list(headR, tailR);
            return FAILURE;
        }

        tail1 = tail1->prev;
    }

    while(carry != 0)
    {
        if(insert_first(headR, tailR, carry % 10) == FAILURE)
        {
            free_list(headR, tailR);
            return FAILURE;
        }

        carry /= 10;
    }

    return SUCCESS;
}

// MULTIPLICATION
int multiplication(Dlist *head1, Dlist *tail1,
                   Dlist *head2, Dlist *tail2,
                   Dlist **headR, Dlist **tailR)
{
    (void)head1;
    (void)head2;

    Dlist *temp = tail2;

    Dlist *resultH = NULL, *resultT = NULL;
    Dlist *partialH = NULL, *partialT = NULL;
    Dlist *sumH = NULL, *sumT = NULL;

    int shift = 0;

    // Initial result is zero
    if(insert_first(&resultH, &resultT, 0) == FAILURE)
        return FAILURE;

    while(temp != NULL)
    {
        // Multiply first number by current digit
        if(multiply_digit(tail1, temp->data,
                          &partialH, &partialT) == FAILURE)
        {
            free_list(&resultH, &resultT);
            free_list(&partialH, &partialT);
            free_list(&sumH, &sumT);
            return FAILURE;
        }

        // Add zeros for place value
        for(int i = 0; i < shift; i++)
        {
            if(insert_last(&partialH, &partialT, 0) == FAILURE)
            {
                free_list(&resultH, &resultT);
                free_list(&partialH, &partialT);
                free_list(&sumH, &sumT);
                return FAILURE;
            }
        }

        // Add partial result
        if(add_abs(resultT, partialT, &sumH, &sumT) == FAILURE)
        {
            free_list(&resultH, &resultT);
            free_list(&partialH, &partialT);
            free_list(&sumH, &sumT);
            return FAILURE;
        }

        free_list(&resultH, &resultT);
        free_list(&partialH, &partialT);

        resultH = sumH;
        resultT = sumT;

        sumH = NULL;
        sumT = NULL;

        temp = temp->prev;
        shift++;
    }

    remove_zeros(&resultH, &resultT);

    *headR = resultH;
    *tailR = resultT;

    return SUCCESS;
}

// DIVISION
// Integer quotient only
int division(Dlist *head1, Dlist *tail1,
             Dlist *head2, Dlist *tail2,
             Dlist **headR, Dlist **tailR)
{
    (void)tail1;

    Dlist *temp = head1;

    Dlist *remH = NULL, *remT = NULL;
    Dlist *newH = NULL, *newT = NULL;

    int count;

    // Check division by zero
    if(head2 == NULL || (head2->data == 0 && head2 == tail2))
   {
    printf("Error: Division by zero is not allowed.\n");
    return FAILURE;
    }

    while(temp != NULL)
    {
        // Bring down next digit
        if(insert_last(&remH, &remT, temp->data) == FAILURE)
        {
            free_list(&remH, &remT);
            free_list(&newH, &newT);
            free_list(headR, tailR);
            return FAILURE;
        }

        remove_zeros(&remH, &remT);

        count = 0;

        // Repeatedly subtract divisor
        while(compare(remH, head2) >= 0)
        {
            newH = NULL;
            newT = NULL;

            if(subtract_abs(remT, tail2, &newH, &newT) == FAILURE)
            {
                free_list(&remH, &remT);
                free_list(&newH, &newT);
                free_list(headR, tailR);
                return FAILURE;
            }

            free_list(&remH, &remT);

            remH = newH;
            remT = newT;

            // Transfer ownership to remH and remT
            newH = NULL;
            newT = NULL;

            count++;
        }

        // Store quotient digit
        if(insert_last(headR, tailR, count) == FAILURE)
        {
            free_list(&remH, &remT);
            free_list(&newH, &newT);
            free_list(headR, tailR);
            return FAILURE;
        }

        temp = temp->next;
    }

    remove_zeros(headR, tailR);

    free_list(&remH, &remT);
    free_list(&newH, &newT);

    return SUCCESS;
}

// PRINT RESULT
void print_list(Dlist *head, int sign)
{
    Dlist *temp = head;

    printf("Result: ");

    if(sign == -1)
        printf("-");

    while(temp != NULL)
    {
        printf("%d", temp->data);
        temp = temp->next;
    }

    printf("\n");
}

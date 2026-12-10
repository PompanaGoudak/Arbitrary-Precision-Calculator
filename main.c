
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

// Check whether the result is zero
static int is_zero(Dlist *head)
{
    if(head == NULL)
    {
        return 1;
    }

    while(head != NULL)
    {
        if(head->data != 0)
        {
            return 0;
        }

        head = head->next;
    }

    return 1;
}

int main(int argc, char *argv[])
{
    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *headR = NULL, *tailR = NULL;

    int sign1 = 1, sign2 = 1;
    int sign = 1;
    int sub_sign = 1;
    int ret = SUCCESS;

    char *num1;
    char *num2;

    // Validate command line arguments
    if(validate_CLA(argc, argv) == FAILURE)
    {
        printf("Error: Invalid command-line arguments.\n");
        printf("Usage: ./APC.out <operand1> <operator> <operand2>\n");
        printf("Supported operators: +, -, x, /\n");
        return FAILURE;
    }

    // Get the signs of both operands
    num1 = argv[1];
    num2 = argv[3];

    if(*num1 == '-')
    {
        sign1 = -1;
        num1++;
    }
    else if(*num1 == '+')
    {
        num1++;
    }

    if(*num2 == '-')
    {
        sign2 = -1;
        num2++;
    }
    else if(*num2 == '+')
    {
        num2++;
    }

    // Convert first operand magnitude into DLL
    if(convert_to_list(num1, &head1, &tail1) == FAILURE)
    {
        printf("Error:Memory allocation failed.\n");
        ret = FAILURE;
        goto cleanup;
    }

    // Convert second operand magnitude into DLL
    if(convert_to_list(num2, &head2, &tail2) == FAILURE)
    {
        printf("Error:Memory allocation failed.\n");
        ret = FAILURE;
        goto cleanup;
    }

    // Addition
    if(strcmp(argv[2], "+") == 0)
    {
        if(sign1 == sign2)
        {
            ret = addition(head1, tail1, head2, tail2,
                           &headR, &tailR);

            sign = sign1;
        }
        else
        {
            ret = subtraction(head1, tail1, head2, tail2,
                              &headR, &tailR, &sub_sign);

            sign = sign1 * sub_sign;
        }
    }

    // Subtraction
    else if(strcmp(argv[2], "-") == 0)
    {
        // A - B is the same as A + (-B)
        sign2 = -sign2;

        if(sign1 == sign2)
        {
            ret = addition(head1, tail1, head2, tail2,
                           &headR, &tailR);

            sign = sign1;
        }
        else
        {
            ret = subtraction(head1, tail1, head2, tail2,
                              &headR, &tailR, &sub_sign);

            sign = sign1 * sub_sign;
        }
    }

    // Multiplication
    else if(strcmp(argv[2], "x") == 0)
    {
        ret = multiplication(head1, tail1, head2, tail2,
                             &headR, &tailR);

        sign = sign1 * sign2;
    }

    // Division
    else if(strcmp(argv[2], "/") == 0)
    {
        ret = division(head1, tail1, head2, tail2,
                       &headR, &tailR);

        sign = sign1 * sign2;
    }

    if(ret == FAILURE)
    {
        if(strcmp(argv[2], "/") != 0)
        {
            printf("Error: Operation failed due to memory allocation.\n");
        }
    }
    else
    {
        // Zero should never have a negative sign
        if(is_zero(headR))
        {
            sign = 1;
        }

        print_list(headR, sign);
    }

cleanup:
    // Free all allocated linked lists
    free_list(&head1, &tail1);
    free_list(&head2, &tail2);
    free_list(&headR, &tailR);

    return ret;
}

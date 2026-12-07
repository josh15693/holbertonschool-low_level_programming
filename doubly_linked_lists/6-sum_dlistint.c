#include "lists.h"
/**
 * sum_dlistint - returns the sum of all the data (n) of a dlistint_t list
 * @head: pointer to the first node of the list
 *
 * Return: the sum of all the n values, or 0 if the list is empty
 */
int sum_dlistint(dlistint_t *head)
{
    int total = 0;

    if (head == NULL)
        return (0);
    while (head != NULL)
    {
        total = total + head->n;
        head = head->next;
    }
    return (total);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   low_disorder_checks.c                              :+:    :+:            */
/*                                                     +:+                    */
/*   By: shicai <shicai@student.codam.nl>             +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/12/01 00:00:00 by shicai        #+#    #+#                 */
/*   Updated: 2026/12/01 00:00:00 by shicai        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Read from the smallest node and wrap from the bottom back to the top. */
int	can_sort_with_rotation(t_stack *a, t_node *smallest)
{
	t_node	*current;
	t_node	*next;

	current = smallest;
	next = current->next;
	if (!next)
		next = a->top;
	while (next != smallest)
	{
		if (current->value > next->value)
			return (0);
		current = next;
		next = current->next;
		if (!next)
			next = a->top;
	}
	return (1);
}

/* Count decreases between the nodes we keep, including the wrap to the top. */
static int	sorted_after_removal(t_node *current, t_node *removed)
{
	t_node	*first_kept;
	t_node	*previous_kept;
	int		drops;

	first_kept = NULL;
	previous_kept = NULL;
	drops = 0;
	while (current)
	{
		if (current != removed)
		{
			if (!first_kept)
				first_kept = current;
			if (previous_kept && previous_kept->value > current->value)
				drops++;
			previous_kept = current;
		}
		current = current->next;
	}
	if (previous_kept && previous_kept->value > first_kept->value)
		drops++;
	return (drops <= 1);
}

t_node	*find_misplaced_node(t_stack *a)
{
	t_node	*left;
	t_node	*right;

	left = a->top;
	while (left->next && left->value < left->next->value)
		left = left->next;
	right = left->next;
	if (!right)
		return (NULL);
	if (sorted_after_removal(a->top, left))
		return (left);
	if (sorted_after_removal(a->top, right))
		return (right);
	return (NULL);
}

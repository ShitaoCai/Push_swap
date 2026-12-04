/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   low_disorder_sort.c                                :+:    :+:            */
/*                                                     +:+                    */
/*   By: shicai <shicai@student.codam.nl>             +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/12/01 00:00:00 by shicai        #+#    #+#                 */
/*   Updated: 2026/12/01 22:35:18 by shicai        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static t_node	*find_smallest(t_stack *a)
{
	t_node	*current;
	t_node	*smallest;

	smallest = a->top;
	current = a->top;
	while (current)
	{
		if (current->value < smallest->value)
			smallest = current;
		current = current->next;
	}
	return (smallest);
}

static void	rotate_to_top(t_stack *a, t_node *target)
{
	t_node	*node;
	int		steps;

	node = a->top;
	steps = 0;
	while (node != target)
	{
		node = node->next;
		steps++;
	}
	if (steps <= a->size / 2)
	{
		while (a->top != target)
			ra(a);
	}
	else
	{
		while (a->top != target)
			rra(a);
	}
}

/* Read from the smallest node and wrap from the bottom back to the top. */
static int	can_sort_with_rotation(t_stack *a, t_node *smallest)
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

void	low_disorder_sort(t_stack *a, t_stack *b)
{
	t_node	*smallest;

	if (a->size <= 3)
	{
		small_sort(a);
		return ;
	}
	smallest = find_smallest(a);
	if (can_sort_with_rotation(a, smallest))
		rotate_to_top(a, smallest);
	else
		simple_sort(a, b);
}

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

/* Put the value back directly before the smallest value greater than it. */
static void	reinsert_from_b(t_stack *a, t_stack *b)
{
	t_node	*current;
	t_node	*next_larger;
	int		value;

	value = b->top->value;
	next_larger = NULL;
	current = a->top;
	while (current)
	{
		if (current->value > value
			&& (!next_larger || current->value < next_larger->value))
			next_larger = current;
		current = current->next;
	}
	if (!next_larger)
		next_larger = find_smallest(a);
	rotate_to_top(a, next_larger);
	pa(a, b);
}

int	try_low_disorder_sort(t_stack *a, t_stack *b)
{
	t_node	*smallest;
	t_node	*misplaced;

	if (a->size < 2)
		return (1);
	smallest = find_smallest(a);
	if (can_sort_with_rotation(a, smallest))
	{
		rotate_to_top(a, smallest);
		return (1);
	}
	misplaced = find_misplaced_node(a);
	if (!misplaced)
		return (0);
	rotate_to_top(a, misplaced);
	pb(a, b);
	reinsert_from_b(a, b);
	rotate_to_top(a, find_smallest(a));
	return (1);
}

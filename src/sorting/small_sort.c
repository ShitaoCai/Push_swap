/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   small_sort.c                                       :+:    :+:            */
/*                                                     +:+                    */
/*   By: shicai <shicai@student.codam.nl>             +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/28 12:14:06 by shicai        #+#    #+#                 */
/*   Updated: 2026/11/28 12:30:20 by shicai        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_three(t_stack *a);

void	small_sort(t_stack *a)
{
	if (a->size == 2 && a->top->value > a->bottom->value)
		sa(a);
	else if (a->size == 3)
		sort_three(a);
}

static void	sort_three(t_stack *a)
{
	int	top;
	int	middle;
	int	bottom;

	top = a->top->value;
	middle = a->top->next->value;
	bottom = a->bottom->value;
	if (top > middle && top > bottom)
		ra(a);
	else if (middle > top && middle > bottom)
		rra(a);
	if (a->top->value > a->top->next->value)
		sa(a);
}

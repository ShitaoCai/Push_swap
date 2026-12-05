/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   complex_sort.c                                     :+:    :+:            */
/*                                                     +:+                    */
/*   By: mde-rove <mde-rove@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/12/01 15:41:22 by mde-rove      #+#    #+#                 */
/*   Updated: 2026/12/01 18:37:45 by mde-rove      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	complex_sort(t_stack *a, t_stack *b)
{
	unsigned int	k;
	unsigned int	size;
	t_node			*node;
	
	k = 0;
	if (assign_ranks(a))
		return ;
	node = a -> top;
	while (disorder_ratio(a))
	{
		size = a -> size;
		while (size--)
		{
			if ((node -> rank) >> k & 1)
				ra(a);
			else
				pb(a, b);
			node = a -> top;
		}
		while (b -> top)
			pa(a, b);
		node = a -> top;
		k++;
	}
}

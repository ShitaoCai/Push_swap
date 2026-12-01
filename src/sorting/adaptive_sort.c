/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   adaptive_sort.c                                    :+:    :+:            */
/*                                                     +:+                    */
/*   By: shicai <shicai@student.codam.nl>             +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/30 14:11:34 by shicai        #+#    #+#                 */
/*   Updated: 2026/11/30 14:26:49 by shicai        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* waiting for the complex sort to be plugged in for high disorder */
void	adaptive_sort(t_stack *a, t_stack *b, double disorder)
{
	if (disorder == 0.0)
		return ;
	if (disorder < 0.2)
	{
		if (!try_low_disorder_sort(a, b))
			medium_sort(a, b);
	}
	else if (disorder < 0.5)
		medium_sort(a, b);
	else
		medium_sort(a, b);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   adaptive_sort.c                                    :+:    :+:            */
/*                                                     +:+                    */
/*   By: shicai <shicai@student.codam.nl>             +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/30 14:11:34 by shicai        #+#    #+#                 */
/*   Updated: 2026/12/04 15:28:33 by shicai        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* waiting for the complex sort to be plugged in for high disorder */
t_strategy	adaptive_sort(t_stack *a, t_stack *b, double disorder)
{
	if (disorder == 0.0)
		return (STRATEGY_NONE);
	if (try_rotation_sort(a))
		return (STRATEGY_ROTATION);
	if (disorder < 0.2)
	{
		simple_sort(a, b);
		return (STRATEGY_SIMPLE);
	}
	else if (disorder < 0.5)
	{
		medium_sort(a, b);
		return (STRATEGY_MEDIUM);
	}
	else if (disorder >= 0.5)
	{
		complex_sort(a, b);
		return (STRATEGY_COMPLEX);
	}
	return (STRATEGY_NONE);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   strategy_selector.c                                :+:    :+:            */
/*                                                     +:+                    */
/*   By: shicai <shicai@student.codam.nl>             +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/28 18:18:46 by shicai        #+#    #+#                 */
/*   Updated: 2026/11/28 18:25:25 by shicai        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_strategy	strategy_selector(const char *arg)
{
	if (!arg)
		return (STRATEGY_NONE);
	if (ft_strncmp(arg, "--simple", sizeof("--simple")) == 0)
		return (STRATEGY_SIMPLE);
	if (ft_strncmp(arg, "--medium", sizeof("--medium")) == 0)
		return (STRATEGY_MEDIUM);
	if (ft_strncmp(arg, "--complex", sizeof("--complex")) == 0)
		return (STRATEGY_COMPLEX);
	if (ft_strncmp(arg, "--adaptive", sizeof("--adaptive")) == 0)
		return (STRATEGY_ADAPTIVE);
	return (STRATEGY_NONE);
}

void	run_strategy(t_stack *a, t_stack *b, t_strategy strategy)
{
	if (strategy == STRATEGY_SIMPLE)
		simple_sort(a, b);
	else if (strategy == STRATEGY_MEDIUM)
		medium_sort(a, b);
	else if (strategy == STRATEGY_ADAPTIVE)
		adaptive_sort(a, b, disorder_ratio(a));
}

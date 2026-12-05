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

static int	read_output_flag(const char *arg, t_move_output *output)
{
	if (output->count_only || output->bench)
		return (0);
	if (ft_strncmp(arg, "--count", sizeof("--count")) == 0)
		output->count_only = 1;
	else if (ft_strncmp(arg, "--bench", sizeof("--bench")) == 0)
		output->bench = 1;
	else
		return (0);
	return (1);
}

t_strategy	parse_options(char ***args, t_move_output *output)
{
	t_strategy	strategy;

	strategy = STRATEGY_NONE;
	while (**args)
	{
		if (!read_output_flag(**args, output))
		{
			if (strategy != STRATEGY_NONE)
				break ;
			strategy = strategy_selector(**args);
			if (strategy == STRATEGY_NONE)
				break ;
		}
		(*args)++;
	}
	if (strategy == STRATEGY_NONE)
		return (STRATEGY_ADAPTIVE);
	return (strategy);
}

void	run_strategy(t_stack *a, t_stack *b, t_strategy strategy,
		t_move_output *output)
{
	double		disorder;
	t_strategy	method;

	a->output = output;
	b->output = output;
	disorder = 0.0;
	if (output->bench || strategy == STRATEGY_ADAPTIVE)
		disorder = disorder_ratio(a);
	method = strategy;
	if (strategy == STRATEGY_SIMPLE)
		simple_sort(a, b);
	else if (strategy == STRATEGY_MEDIUM)
		medium_sort(a, b);
	else if (strategy == STRATEGY_COMPLEX)
		complex_sort(a,b);
	else if (strategy == STRATEGY_ADAPTIVE)
		method = adaptive_sort(a, b, disorder);
	if (output->count_only)
	{
		put_move_count(output->count, STDOUT_FILENO);
		ft_putchar_fd('\n', STDOUT_FILENO);
	}
	if (output->bench)
		print_benchmark(output, disorder, strategy, method);
}

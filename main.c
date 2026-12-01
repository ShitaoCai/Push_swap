/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   main.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: mde-rove <mde-rove@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/22 14:31:36 by mde-rove      #+#    #+#                 */
/*   Updated: 2026/12/01 22:39:51 by shicai        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

long long	argument_checker(const char *nptr)
{
	long long	conv;
	long long	minus;

	conv = 0;
	minus = 1;
	if (*nptr == '-')
		minus = -1;
	if (*nptr == '+' || *nptr == '-')
		nptr++;
	if (!(*nptr))
		return (LLONG_MIN);
	while ('0' <= *nptr && *nptr <= '9')
	{
		conv = conv * 10 + (*nptr - '0');
		if ((conv * minus) < INT_MIN || INT_MAX < (conv * minus))
			return (LLONG_MIN);
		nptr++;
	}
	if (*nptr)
		return (LLONG_MIN);
	return (conv * minus);
}

int	is_dupe(t_stack *a, int arg)
{
	t_node	*check;

	check = a->top;
	while (check)
	{
		if (check->value == arg)
			return (1);
		check = check->next;
	}
	return (0);
}

static int	parse_numbers(t_stack *a, char **args)
{
	long long	number;

	while (*args)
	{
		number = argument_checker(*args);
		if (number == LLONG_MIN)
			return (1);
		if (is_dupe(a, (int)number))
			return (1);
		if (add_to_stack_bottom(a, (int)number))
			return (1);
		args++;
	}
	return (0);
}

static int	input_error(t_stack *a)
{
	free_stack(a);
	ft_putendl_fd("Error", STDERR_FILENO);
	return (1);
}

int	main(int argc, char **argv)
{
	t_strategy	strategy;
	t_stack		*a;
	t_stack		*b;

	if (argc < 2)
		return (0);
	argv++;
	strategy = strategy_selector(*argv);
	if (strategy == STRATEGY_COMPLEX)
		return (input_error(NULL));
	if (strategy == STRATEGY_NONE)
		strategy = STRATEGY_ADAPTIVE;
	else
		argv++;
	a = new_stack();
	if (!a || !*argv || parse_numbers(a, argv))
		return (input_error(a));
	b = new_stack();
	if (!b)
		return (input_error(a));
	run_strategy(a, b, strategy);
	free_stack(a);
	free_stack(b);
	return (0);
}

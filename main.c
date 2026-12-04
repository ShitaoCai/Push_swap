/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   main.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: mde-rove <mde-rove@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/22 14:31:36 by mde-rove      #+#    #+#                 */
/*   Updated: 2026/12/04 14:34:00 by shicai        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	input_error(t_stack *a)
{
	free_stack(a);
	ft_putendl_fd("Error", STDERR_FILENO);
	return (1);
}

int	main(int argc, char **argv)
{
	t_strategy		strategy;
	t_stack			*a;
	t_stack			*b;
	t_move_output	output;

	if (argc < 2)
		return (0);
	ft_bzero(&output, sizeof(output));
	argv++;
	strategy = parse_options(&argv, &output);
	if (strategy == STRATEGY_COMPLEX)
		return (input_error(NULL));
	a = new_stack();
	if (!a || !*argv || parse_numbers(a, argv))
		return (input_error(a));
	b = new_stack();
	if (!b)
		return (input_error(a));
	run_strategy(a, b, strategy, &output);
	free_stack(a);
	free_stack(b);
	return (0);
}

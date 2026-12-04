/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   benchmark.c                                        :+:    :+:            */
/*                                                     +:+                    */
/*   By: shicai <shicai@student.codam.nl>             +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/12/04 00:00:00 by shicai        #+#    #+#                 */
/*   Updated: 2026/12/04 00:00:00 by shicai        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	put_move_count(unsigned long long count, int fd)
{
	if (count >= 10)
		put_move_count(count / 10, fd);
	ft_putchar_fd('0' + (char)(count % 10), fd);
}

static void	print_disorder(double disorder)
{
	int	percent;
	int	decimals;

	percent = (int)(disorder * 10000.0 + 0.5);
	decimals = percent % 100;
	ft_putstr_fd("[bench] Disorder: ", STDERR_FILENO);
	ft_putnbr_fd(percent / 100, STDERR_FILENO);
	ft_putchar_fd('.', STDERR_FILENO);
	if (decimals < 10)
		ft_putchar_fd('0', STDERR_FILENO);
	ft_putnbr_fd(decimals, STDERR_FILENO);
	ft_putendl_fd("%", STDERR_FILENO);
}

static void	print_strategy(t_strategy strategy, t_strategy method)
{
	const char	*description;

	description = "Already sorted / O(1)";
	if (method == STRATEGY_SIMPLE)
		description = "Simple / O(n^2)";
	else if (method == STRATEGY_MEDIUM)
		description = "Medium / O(n sqrt(n))";
	else if (method == STRATEGY_COMPLEX)
		description = "Complex / O(n log n)";
	else if (method == STRATEGY_ROTATION)
		description = "Rotation / O(n)";
	ft_putstr_fd("[bench] Strategy: ", STDERR_FILENO);
	if (strategy == STRATEGY_ADAPTIVE)
		ft_putstr_fd("Adaptive -> ", STDERR_FILENO);
	ft_putendl_fd((char *)description, STDERR_FILENO);
}

static void	print_move_counts(t_move_output *output)
{
	int			move;
	const char	*name;

	move = 0;
	while (move < MOVE_COUNT)
	{
		name = move_name((t_move)move);
		ft_putstr_fd("[bench] ", STDERR_FILENO);
		write(STDERR_FILENO, name, ft_strlen(name) - 1);
		ft_putstr_fd(": ", STDERR_FILENO);
		put_move_count(output->per_move[move], STDERR_FILENO);
		ft_putchar_fd('\n', STDERR_FILENO);
		move++;
	}
}

void	print_benchmark(t_move_output *output, double disorder,
		t_strategy strategy, t_strategy method)
{
	print_disorder(disorder);
	print_strategy(strategy, method);
	ft_putstr_fd("[bench] Total operations: ", STDERR_FILENO);
	put_move_count(output->count, STDERR_FILENO);
	ft_putchar_fd('\n', STDERR_FILENO);
	print_move_counts(output);
}

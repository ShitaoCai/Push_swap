/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   move_output.c                                      :+:    :+:            */
/*                                                     +:+                    */
/*   By: shicai <shicai@student.codam.nl>             +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/12/04 14:37:34 by shicai        #+#    #+#                 */
/*   Updated: 2026/12/04 14:37:50 by shicai        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

const char	*move_name(t_move move)
{
	static const char *const	names[MOVE_COUNT] = {
		"sa\n", "sb\n", "ss\n", "pa\n", "pb\n", "ra\n",
		"rb\n", "rr\n", "rra\n", "rrb\n", "rrr\n"
	};

	return (names[move]);
}

void	emit_move(t_stack *stack, t_move move)
{
	t_move_output	*output;
	const char		*name;

	output = stack->output;
	if (output)
	{
		if (output->bench || output->count_only)
			output->count++;
		if (output->bench)
			output->per_move[move]++;
		if (output->count_only)
			return ;
	}
	name = move_name(move);
	write(STDOUT_FILENO, name, ft_strlen(name));
}

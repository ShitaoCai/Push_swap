/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   move_output.c                                      :+:    :+:            */
/*                                                     +:+                    */
/*   By: shicai <shicai@student.codam.nl>             +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/12/03 00:00:00 by shicai        #+#    #+#                 */
/*   Updated: 2026/12/03 00:00:00 by shicai        ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	emit_move(t_stack *stack, const char *move)
{
	if (stack->output)
	{
		stack->output->count++;
		if (stack->output->count_only)
			return ;
	}
	write(STDOUT_FILENO, move, ft_strlen(move));
}

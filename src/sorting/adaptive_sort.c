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

void	adaptive_sort(t_stack *a, t_stack *b)
{
    if (disorder_ratio(a) == 0)
        return ;
    else if (disorder_ratio(a) <= 0.2)
        simple_sort(a, b);
    else if (disorder_ratio(a) <= 0.5 && disorder_ratio(a) >= 0.2)
        medium_sort(a, b);
    else
        ft_printf("Complex sort not done yet...");
        /* complex_sort(a, b); */
    return ;
}

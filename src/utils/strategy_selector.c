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

int strategy_selector(char *s)
{
    if (!s)
        return (0);
    if (ft_strncmp(s, "--simple", sizeof("--simple")) == 0)
	    return (1);
    else if (ft_strncmp(s, "--medium", sizeof("--medium")) == 0)
        return (2);
    else
        return (0);
}

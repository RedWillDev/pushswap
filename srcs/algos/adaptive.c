/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: julasne <julasne@student.42lehavre.fr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:00:00 by julasne           #+#    #+#             */
/*   Updated: 2026/11/30 12:00:00 by julasne          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_sorted(t_stack *stack)
{
	while (stack && stack->next)
	{
		if (stack->value > stack->next->value)
			return (0);
		stack = stack->next;
	}
	return (1);
}

double	compute_disorder(t_stack *stack)
{
	t_stack	*cmp;
	long	mistakes;
	long	pairs;

	mistakes = 0;
	pairs = 0;
	while (stack)
	{
		cmp = stack->next;
		while (cmp)
		{
			pairs++;
			if (stack->value > cmp->value)
				mistakes++;
			cmp = cmp->next;
		}
		stack = stack->next;
	}
	if (!pairs)
		return (0);
	return ((double)mistakes / pairs);
}

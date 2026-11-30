/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   orootn.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: redazzou <redazzou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 20:05:06 by julasne           #+#    #+#             */
/*   Updated: 2026/11/27 18:03:33 by redazzou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	normalize(t_stack *stack)
{
	t_stack	*current;
	t_stack	*compare;
	int		rank;

	current = stack;
	while (current)
	{
		rank = 0;
		compare = stack;
		while (compare)
		{
			if (compare->value < current->value)
				rank++;
			compare = compare->next;
		}
		current->index = rank;
		current = current->next;
	}
}

int	get_max_bits(int max_index)
{
	int	bits;

	bits = 0;
	while (max_index > 0)
	{
		max_index = max_index / 2;
		bits++;
	}
	return (bits);
}

void	radix_sort(t_stack **stacka, t_stack **stackb)
{
	int	len;
	int	max_bits;
	int	i;
	int	j;

	len = ft_lstsize(*stacka);
	max_bits = get_max_bits(len - 1);
	i = 0;
	while (i < max_bits)
	{
		j = 0;
		while (j < len)
		{
			if (((*stacka)->index >> i) & 1)
				ra(stacka);
			else
				pb(stackb, stacka);
			j++;
		}
		while (*stackb)
			pa(stacka, stackb);
		i++;
	}
}

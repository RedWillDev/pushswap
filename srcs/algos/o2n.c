/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   o2n.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: redazzou <redazzou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 14:27:51 by julasne           #+#    #+#             */
/*   Updated: 2026/11/27 18:03:43 by redazzou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	smaller_pos(t_stack *stack)
{
	int	min;
	int	pos;
	int	min_pos;

	if (!stack)
		return (-1);
	pos = 0;
	min_pos = 0;
	min = stack->value;
	while (stack)
	{
		if (stack->value < min)
		{
			min = stack->value;
			min_pos = pos;
		}
		stack = stack->next;
		pos++;
	}
	return (min_pos);
}

void	put_min_top(t_stack **stacka)
{
	int	len;
	int	pos_min;

	len = ft_lstsize(*stacka);
	pos_min = smaller_pos(*stacka);
	if (pos_min <= len / 2)
	{
		while (pos_min > 0)
		{
			ra(stacka);
			pos_min--;
		}
	}
	else
	{
		while (pos_min < len)
		{
			rra(stacka);
			pos_min++;
		}
	}
}

void	sort_three(t_stack **stacka)
{
	t_stack	*f;

	f = *stacka;
	if (!f || !f->next)
		return ;
	if (f->next->next && f->value > f->next->value
		&& f->value > f->next->next->value)
		ra(stacka);
	else if (f->next->next && f->next->value > f->value
		&& f->next->value > f->next->next->value)
		rra(stacka);
	if ((*stacka)->value > (*stacka)->next->value)
		sa(*stacka);
}

void	o2n(t_stack **stacka, t_stack **stackb)
{
	while (ft_lstsize(*stacka) > 3 && !is_sorted(*stacka))
	{
		put_min_top(stacka);
		pb(stackb, stacka);
	}
	sort_three(stacka);
	while (*stackb)
		pa(stacka, stackb);
}

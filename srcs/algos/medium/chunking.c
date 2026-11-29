/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunking.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 20:10:41 by julasne           #+#    #+#             */
/*   Updated: 2026/11/29 15:54:03 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	sqr_ntrph(int sqr)
{
	double	x;
	double	a;
	double	erreur;
	double	xn;

	if (sqr < 0 || sqr == 1)
		return (1);
	if (sqr == 0)
		return (0);
	a = sqr;
	x = a;
	erreur = 1;
	while (erreur > EPS)
	{
		xn = (x + a / x) / 2;
		erreur = xn - x;
		if (erreur < 0)
			erreur -= erreur;
		x = xn;
	}
	if ((int)x * (int)x < sqr)
		return ((int)x + 1);
	return ((int)x);
}

void	push_chunks_to_b(t_stack **a, t_stack **b)
{
	int	i;
	int	chunk_size;

	i = 0;
	chunk_size = sqr_ntrph(ft_lstsize(*a));
	while (*a)
	{
		if ((*a)->index <= i)
		{
			pb(a, b);
			rb(b);
			i++;
		}
		else if ((*a)->index <= i + chunk_size)
		{
			pb(a, b);
			i++;
		}
		else
			ra(a);
	}
}

int	get_max_pos(t_stack *b)
{
	int	max_idx;
	int	max_pos;
	int	pos;

	max_idx = -1;
	max_pos = 0;
	pos = 0;
	while (b)
	{
		if (b->index > max_idx)
		{
			max_idx = b->index;
			max_pos = pos;
		}
		b = b->next;
		pos++;
	}
	return (max_pos);
}

void	push_back_to_a(t_stack **a, t_stack **b)
{
	int	size_b;
	int	max_pos;

	size_b = stack_size(*b);
	while (*b)
	{
		max_pos = get_max_pos(*b);
		if (max_pos <= size_b / 2)
		{
			while (max_pos-- > 0)
				rb(b);
		}
		else
		{
			while (max_pos++ < size_b)
				rrb(b);
		}
		pa(a, b);
		size_b--;
	}
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: julasne <julasne@student.42lehavre.fr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:00:00 by julasne           #+#    #+#             */
/*   Updated: 2026/11/30 12:00:00 by julasne          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_count(char *name, int count, char end)
{
	ft_putstr_fd(name, 2);
	ft_putstr_fd(": ", 2);
	ft_putnbr_fd(count, 2);
	ft_putchar_fd(end, 2);
}

static void	print_disorder(double disorder)
{
	long	pct;

	pct = (long)(disorder * 10000 + 0.5);
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd(pct / 100, 2);
	ft_putchar_fd('.', 2);
	ft_putchar_fd(pct % 100 / 10 + '0', 2);
	ft_putchar_fd(pct % 10 + '0', 2);
	ft_putstr_fd("%\n", 2);
}

static void	print_strategy(int strat, int used)
{
	ft_putstr_fd("[bench] strategy: ", 2);
	if (strat == STRAT_ADAPTIVE)
		ft_putstr_fd("Adaptive", 2);
	else if (strat == STRAT_SIMPLE)
		ft_putstr_fd("Simple", 2);
	else if (strat == STRAT_MEDIUM)
		ft_putstr_fd("Medium", 2);
	else
		ft_putstr_fd("Complex", 2);
	if (used == STRAT_SIMPLE)
		ft_putstr_fd(" / O(n^2)\n", 2);
	else if (used == STRAT_MEDIUM)
		ft_putstr_fd(" / O(n*sqrt(n))\n", 2);
	else
		ft_putstr_fd(" / O(n log n)\n", 2);
}

static void	print_total(int *counts)
{
	int	total;
	int	i;

	total = 0;
	i = 0;
	while (i < OP_COUNT)
		total += counts[i++];
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd(total, 2);
	ft_putchar_fd('\n', 2);
}

void	print_bench(double disorder, int strat, int used)
{
	int	*c;

	c = op_counts();
	print_disorder(disorder);
	print_strategy(strat, used);
	print_total(c);
	ft_putstr_fd("[bench] ", 2);
	print_count("sa", c[OP_SA], ' ');
	print_count("sb", c[OP_SB], ' ');
	print_count("ss", c[OP_SS], ' ');
	print_count("pa", c[OP_PA], ' ');
	print_count("pb", c[OP_PB], '\n');
	ft_putstr_fd("[bench] ", 2);
	print_count("ra", c[OP_RA], ' ');
	print_count("rb", c[OP_RB], ' ');
	print_count("rr", c[OP_RR], ' ');
	print_count("rra", c[OP_RRA], ' ');
	print_count("rrb", c[OP_RRB], ' ');
	print_count("rrr", c[OP_RRR], '\n');
}

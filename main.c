/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 20:09:54 by julasne           #+#    #+#             */
/*   Updated: 2026/11/29 16:02:37 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	print_error(char *args, t_stack **stacka)
{
	if (args)
		free(args);
	free_stack(stacka);
	write(2, "Error\n", 6);
	return (1);
}

static int	parse_options(int ac, char **av, int *strat, int *bench)
{
	int	i;
	int	has_strat;

	i = 1;
	has_strat = 0;
	*strat = STRAT_ADAPTIVE;
	*bench = 0;
	while (i < ac && av[i][0] == '-' && av[i][1] == '-')
	{
		if (!ft_strncmp(av[i], "--bench", 8) && !(*bench))
			*bench = 1;
		else if (valid_strat(av[i]) && !has_strat)
		{
			*strat = strat_selector(av[i]);
			has_strat = 1;
		}
		else
			return (-1);
		i++;
	}
	return (i - 1);
}

static void	sort_stack(t_stack **stacka, t_stack **stackb, int *opt)
{
	double	disorder;
	int		used;

	normalize(*stacka);
	disorder = compute_disorder(*stacka);
	used = select_strategy(*stacka, opt[0], disorder);
	if (!is_sorted(*stacka))
	{
		if (used == STRAT_SIMPLE)
			o2n(stacka, stackb);
		else if (used == STRAT_MEDIUM)
			medium_sort(stacka, stackb);
		else
			radix_sort(stacka, stackb);
	}
	if (opt[1])
		print_bench(disorder, opt[0], used);
}

int	main(int ac, char **av)
{
	t_stack	*stacka;
	t_stack	*stackb;
	char	*args;
	int		opt[2];
	int		flagged;

	stacka = NULL;
	stackb = NULL;
	if (ac <= 1)
		return (0);
	flagged = parse_options(ac, av, &opt[0], &opt[1]);
	if (flagged < 0)
		return (print_error(NULL, &stacka));
	if (1 + flagged >= ac)
		return (0);
	args = normalize_args(ac, av, flagged);
	if (!args || !checkargument(args) || !create_stack(args, &stacka))
		return (print_error(args, &stacka));
	free(args);
	sort_stack(&stacka, &stackb, opt);
	free_stack(&stacka);
	free_stack(&stackb);
	return (0);
}

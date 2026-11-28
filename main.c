/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: redazzou <redazzou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 20:09:54 by julasne           #+#    #+#             */
/*   Updated: 2026/11/28 18:05:05 by redazzou         ###   ########.fr       */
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
	normalize(stacka);
	if (opt[0] == STRAT_SIMPLE)
		o2n(&stacka, &stackb);
	else if (opt[0] == STRAT_MEDIUM)
		return (print_error(NULL, &stacka));
	else
		radix_sort(&stacka, &stackb);
	free_stack(&stacka);
	free_stack(&stackb);
	return (0);
}

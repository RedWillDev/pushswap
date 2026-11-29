/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strategy.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 20:09:54 by julasne           #+#    #+#             */
/*   Updated: 2026/11/29 15:55:12 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_strategy	strat_selector(char *av)
{
	if (!ft_strncmp(av, "--adaptive", 11))
		return (STRAT_ADAPTIVE);
	if (!ft_strncmp(av, "--medium", 9))
		return (STRAT_MEDIUM);
	if (!ft_strncmp(av, "--complex", 10))
		return (STRAT_COMPLEX);
	if (!ft_strncmp(av, "--simple", 9))
		return (STRAT_SIMPLE);
	return (STRAT_ADAPTIVE);
}

int	valid_strat(char *arg)
{
	return (!ft_strncmp(arg, "--adaptive", 11)
		|| !ft_strncmp(arg, "--medium", 9)
		|| !ft_strncmp(arg, "--complex", 10)
		|| !ft_strncmp(arg, "--simple", 9));
}

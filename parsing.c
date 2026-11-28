/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: redazzou <redazzou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 19:58:25 by julasne           #+#    #+#             */
/*   Updated: 2026/11/28 16:29:11 by redazzou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <limits.h>

t_strategy	strat_selector(char *av)
{
	if (!ft_strncmp(av, "--adaptive", 11))
		return (STRAT_ADAPTIVE);
	else if (!ft_strncmp(av, "--medium", 9))
		return (STRAT_MEDIUM);
	else if (!ft_strncmp(av, "--complex", 10))
		return (STRAT_COMPLEX);
	else if (!ft_strncmp(av, "--simple", 9))
		return (STRAT_SIMPLE);
	return (STRAT_ADAPTIVE);
}

static int	check_overflow_and_dup(t_stack *stack, char *str)
{
	long	res;
	int		sign;
	int		i;

	res = 0;
	sign = 1;
	i = 0;
	if (str[i] == '-' || str[i] == '+')
		if (str[i++] == '-')
			sign = -1;
	while (str[i])
	{
		res = (res * 10) + (str[i++] - '0');
		if ((res * sign) > INT_MAX || (res * sign) < INT_MIN)
			return (0);
	}
	while (stack)
	{
		if (stack->value == (int)(res * sign))
			return (0);
		stack = stack->next;
	}
	return (1);
}

int	checkargument(char *av)
{
	size_t	j;

	if (!av || !av[0])
		return (0);
	j = 0;
	while (av[j])
	{
		if ((av[j] == '+' || av[j] == '-')
			&& (j == 0 || av[j - 1] == ' ') && ft_isdigit(av[j + 1]))
			j++;
		else if (ft_isdigit(av[j]) || av[j] == ' ')
			j++;
		else
			return (0);
	}
	return (ft_wordcount(av, ' '));
}

static void	free_split(char **buffer)
{
	size_t	i;

	i = 0;
	while (buffer[i])
	{
		free(buffer[i]);
		i++;
	}
	free(buffer);
}

t_stack	*create_stack(char *av, t_stack **stack)
{
	size_t	i;
	char	**buffer;
	t_stack	*new;

	buffer = ft_split(av, ' ');
	if (!buffer)
		return (NULL);
	i = 0;
	while (buffer[i])
	{
		if (!check_overflow_and_dup(*stack, buffer[i]))
			return (free_split(buffer), NULL);
		new = ft_lstnew(ft_atoi(buffer[i++]));
		if (!new)
			return (free_split(buffer), NULL);
		new->index = 0;
		ft_lstadd_back(stack, new);
	}
	free_split(buffer);
	return (*stack);
}
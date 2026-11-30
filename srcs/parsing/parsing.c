/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 19:58:25 by julasne           #+#    #+#             */
/*   Updated: 2026/11/29 16:13:02 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <limits.h>

static int	check_overflow(char *str, long *res)
{
	long	limit;
	int		sign;
	int		i;

	*res = 0;
	sign = 1;
	i = 0;
	if (str[i] == '-' || str[i] == '+')
		if (str[i++] == '-')
			sign = -1;
	limit = INT_MAX;
	if (sign < 0)
		limit = (long)INT_MAX + 1;
	while (str[i])
	{
		if (*res > (limit - (str[i] - '0')) / 10)
			return (0);
		*res = (*res * 10) + (str[i++] - '0');
	}
	*res *= sign;
	return (1);
}

static int	check_overflow_and_dup(t_stack *stack, char *str)
{
	long	res;

	if (!check_overflow(str, &res))
		return (0);
	while (stack)
	{
		if (stack->value == (int)res)
			return (0);
		stack = stack->next;
	}
	return (1);
}

int	checkargument(char *av)
{
	size_t	j;
	int		digit;

	if (!av || !av[0])
		return (0);
	j = 0;
	while (av[j])
	{
		while (av[j] == ' ')
			j++;
		if (!av[j])
			break ;
		if (av[j] == '+' || av[j] == '-')
			j++;
		digit = 0;
		while (ft_isdigit(av[j]))
		{
			digit = 1;
			j++;
		}
		if (!digit || (av[j] && av[j] != ' '))
			return (0);
	}
	return (ft_count_words(av, ' '));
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

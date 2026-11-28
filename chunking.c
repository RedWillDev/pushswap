/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunking.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: redazzou <redazzou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 20:10:41 by julasne           #+#    #+#             */
/*   Updated: 2026/11/28 16:37:07 by redazzou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

double	sqr_ntrph(int sqr)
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
	return (xn);
}

static size_t	get_args_len(int ac, char **av, int flagged)
{
	size_t	i;
	size_t	len;

	i = 1 + flagged;
	len = 0;
	while (i < (size_t)ac)
		len += ft_strlen(av[i++]) + 1;
	return (len);
}

static int	copy_args(char *args, char **av, int ac, int flagged)
{
	size_t	i;
	size_t	j;
	size_t	k;
	int		has_char;

	i = 1 + flagged;
	j = 0;
	while (i < (size_t)ac)
	{
		k = 0;
		has_char = 0;
		while (av[i][k])
		{
			if (av[i][k] != ' ' && ++has_char)
				args[j++] = av[i][k];
			else if (j > 0 && args[j - 1] != ' ')
				args[j++] = ' ';
			k++;
		}
		if (!has_char)
			return (0);
		if (i++ + 1 < (size_t)ac && args[j - 1] != ' ')
			args[j++] = ' ';
	}
	return (1);
}

char	*normalize_args(int ac, char **av, int flagged)
{
	char	*args;
	size_t	len;

	if (1 + flagged >= ac)
		return (NULL);
	args = ft_calloc(get_args_len(ac, av, flagged) + 1, sizeof(char));
	if (!args)
		return (NULL);
	if (!copy_args(args, av, ac, flagged))
		return (free(args), NULL);
	len = ft_strlen(args);
	if (len > 0 && args[len - 1] == ' ')
		args[len - 1] = '\0';
	return (args);
}
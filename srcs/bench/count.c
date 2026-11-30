/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   count.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: julasne <julasne@student.42lehavre.fr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:00:00 by julasne           #+#    #+#             */
/*   Updated: 2026/11/30 12:00:00 by julasne          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	*op_counts(void)
{
	static int	counts[OP_COUNT];

	return (counts);
}

void	count_op(t_op op)
{
	op_counts()[op]++;
}

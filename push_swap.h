/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 14:28:25 by julasne           #+#    #+#             */
/*   Updated: 2026/11/29 16:06:20 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# define EPS 0.1f

# include <unistd.h>
# include <limits.h>
# include "libft/libft.h"

typedef enum e_strategy
{
	STRAT_ADAPTIVE,
	STRAT_SIMPLE,
	STRAT_MEDIUM,
	STRAT_COMPLEX
}	t_strategy;

typedef enum e_op
{
	OP_SA,
	OP_SB,
	OP_SS,
	OP_PA,
	OP_PB,
	OP_RA,
	OP_RB,
	OP_RR,
	OP_RRA,
	OP_RRB,
	OP_RRR,
	OP_COUNT
}	t_op;

void		s(t_stack *stack);
void		sa(t_stack *stack);
void		sb(t_stack *stack);
void		ss(t_stack *stacka, t_stack *stackb);
void		p(t_stack **stack1, t_stack **stack2);
void		pa(t_stack **stacka, t_stack **stackb);
void		pb(t_stack **stackb, t_stack **stacka);
void		r(t_stack **stack);
void		rb(t_stack **stack);
void		ra(t_stack **stack);
void		rr(t_stack **stacka, t_stack **stackb);
void		rrbase(t_stack **stack);
void		rra(t_stack **stack);
void		rrb(t_stack **stack);
void		rrr(t_stack **stacka, t_stack **stackb);
int			smaller_pos(t_stack *stack);
void		put_min_top(t_stack **stacka);
void		o2n(t_stack **stack1a, t_stack **stackb);
void		normalize(t_stack *stack);
int			get_max_bits(int max_index);
void		radix_sort(t_stack **stacka, t_stack **stackb);
t_strategy	strat_selector(char *av);
int			valid_strat(char *arg);
int			checkargument(char *av);
t_stack		*create_stack(char *av, t_stack **stack);
char		*normalize_args(int ac, char **av, int flagged);
void		free_stack(t_stack **stack);
int			sqr_ntrph(int sqr);
t_stack		*ft_lstnew(int value);
int			ft_lstsize(t_stack *lst);
t_stack		*ft_lstlast(t_stack *lst);
void		ft_lstadd_back(t_stack **stack, t_stack *new);
void		push_back_to_a(t_stack **a, t_stack **b);
int			get_max_pos(t_stack *b);
void		push_chunks_to_b(t_stack **a, t_stack **b);
void		medium_sort(t_stack **a, t_stack **b);
void		sort_three(t_stack **stacka);
int			is_sorted(t_stack *stack);
double		compute_disorder(t_stack *stack);
int			select_strategy(t_stack *stacka, int strat, double disorder);
int			*op_counts(void);
void		count_op(t_op op);
void		print_bench(double disorder, int strat, int used);
#endif

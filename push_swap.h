/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: julasne <julasne@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 14:28:25 by julasne           #+#    #+#             */
/*   Updated: 2026/11/28 16:59:00 by julasne          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# define EPS 0.1f

# include <unistd.h>
# include <stdio.h>
# include <limits.h>
# include "libft/libft.h"

typedef enum e_strategy
{
	STRAT_ADAPTIVE,
	STRAT_SIMPLE,
	STRAT_MEDIUM,
	STRAT_COMPLEX
}	t_strategy;

typedef struct s_stack
{
	int				value;
	int				index;
	struct s_stack	*next;
}	t_stack;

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
int			ft_wordcount(char const *s, char c);
double		sqr_ntrph(int sqr);
t_stack		*ft_lstnew(int value);
void		ft_lstadd_front(t_stack **lst, t_stack *new);
int			ft_lstsize(t_stack *lst);
t_stack		*ft_lstlast(t_stack *lst);
void		ft_lstadd_back(t_stack **stack, t_stack *new);
void		ft_lstdelone(t_stack *lst, void (*del)(int));
void		ft_lstclear(t_stack **lst, void (*del)(int));
void		ft_lstiter(t_stack *lst, void (*f)(int));

#endif
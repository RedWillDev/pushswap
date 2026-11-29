#include "push_swap.h"

void	medium_sort(t_stack **a, t_stack **b)
{
	push_chunks_to_b(a, b);
	push_back_to_a(a, b);
}
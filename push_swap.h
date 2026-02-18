#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>

/*
** Структура узла двусвязного списка.
** value: исходное число.
** index: порядковый номер после сортировки (0..N-1).
** next: указатель на следующий элемент.
** prev: указатель на предыдущий элемент (критично для rra/rrb).
*/
typedef struct s_stack
{
	int				value;
	int				index;
	struct s_stack	*next;
	struct s_stack	*prev;
}	t_stack;

// --- УПРАВЛЕНИЕ ПАМЯТЬЮ И СПИСКОМ (stack_utils.c) ---
t_stack	*ft_lstnew_ps(int value);
t_stack	*ft_lstlast(t_stack *lst);
void	ft_lstadd_back(t_stack **lst, t_stack *new);
int		stack_size(t_stack *lst);
void	free_stack(t_stack **stack);

// --- ВАЛИДАЦИЯ И ПАРСИНГ (validation.c) ---
void	error_exit(t_stack **a, t_stack **b);
int		check_dup(t_stack *a, int n);
long	ft_atoi_ps(const char *str, t_stack **a, t_stack **b);

// --- УТИЛИТЫ ДЛЯ СТРОК (split_utils.c) ---
char	**ft_split(char const *s, char c);
void	free_split(char **str);

// --- КОМАНДЫ (operations_*.c) ---
// Swap
void	sa(t_stack **a);
void	sb(t_stack **b);
void	ss(t_stack **a, t_stack **b);
// Push
void	pa(t_stack **a, t_stack **b);
void	pb(t_stack **a, t_stack **b);
// Rotate
void	ra(t_stack **a);
void	rb(t_stack **b);
void	rr(t_stack **a, t_stack **b);
// Reverse Rotate
void	rra(t_stack **a);
void	rrb(t_stack **b);
void	rrr(t_stack **a, t_stack **b);

// --- АЛГОРИТМЫ СОРТИРОВКИ (sort_*.c, index.c) ---
void	sort_three(t_stack **a);
void	sort_five(t_stack **a, t_stack **b);
void	sort_big(t_stack **a, t_stack **b);
void	fill_index(t_stack *a);

#endif
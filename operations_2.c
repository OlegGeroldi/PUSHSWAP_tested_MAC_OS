#include "push_swap.h"

/*
** Внутренняя функция ROTATE.
** Сдвигает все элементы стека на одну позицию ВВЕРХ.
** Первый элемент становится последним.
*/
static void	rotate_stack(t_stack **stack)
{
	t_stack	*first;
	t_stack	*last;

	// Если стек пуст или в нем всего 1 элемент — вращать нечего
	if (!*stack || !(*stack)->next)
		return ;

	first = *stack;
	last = ft_lstlast(*stack); // Находим текущий хвост

	// 1. Делаем второй элемент новой головой
	*stack = first->next;
	(*stack)->prev = NULL; // У новой головы не может быть prev

	// 2. Отсоединяем старую голову
	first->next = NULL; 

	// 3. Приклеиваем старую голову к старому хвосту
	last->next = first;
	first->prev = last; // ОБЯЗАТЕЛЬНО: восстанавливаем обратную связь
}

// --- КОМАНДЫ ---

void	ra(t_stack **a)
{
	rotate_stack(a);
	write(1, "ra\n", 3);
}

void	rb(t_stack **b)
{
	rotate_stack(b);
	write(1, "rb\n", 3);
}

void	rr(t_stack **a, t_stack **b)
{
	rotate_stack(a);
	rotate_stack(b);
	write(1, "rr\n", 3);
}
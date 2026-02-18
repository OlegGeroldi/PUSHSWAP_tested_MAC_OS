#include "push_swap.h"

/*
** Внутренняя функция REVERSE ROTATE.
** Сдвигает все элементы ВНИЗ.
** Последний элемент становится первым.
*/
static void	rev_rotate_stack(t_stack **stack)
{
	t_stack	*last;

	// Если элементов 0 или 1, менять нечего
	if (!*stack || !(*stack)->next)
		return ;

	// 1. Находим последний элемент
	last = ft_lstlast(*stack);
	
	// 2. "Отрезаем" последний элемент от списка.
	// last->prev — это предпоследний элемент. Теперь он станет новым хвостом.
	last->prev->next = NULL;

	// 3. Перемещаем 'last' в начало
	last->next = *stack;      // Старая голова становится второй
	last->prev = NULL;        // У новой головы нет 'prev'
	
	// 4. Привязываем старую голову к новой
	(*stack)->prev = last;
	
	// 5. Обновляем указатель головы
	*stack = last;
}

// --- КОМАНДЫ ---

void	rra(t_stack **a)
{
	rev_rotate_stack(a);
	write(1, "rra\n", 4);
}

void	rrb(t_stack **b)
{
	rev_rotate_stack(b);
	write(1, "rrb\n", 4);
}

void	rrr(t_stack **a, t_stack **b)
{
	rev_rotate_stack(a);
	rev_rotate_stack(b);
	write(1, "rrr\n", 4);
}
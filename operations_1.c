#include "push_swap.h"

/*
** Внутренняя функция SWAP.
** Меняет местами первый и второй элементы стека.
** Работает с указателями next и prev, чтобы не сломать двусвязность.
*/
static void	swap_stack(t_stack **stack)
{
	t_stack	*first;
	t_stack	*second;

	// Если элементов < 2, менять нечего
	if (!*stack || !(*stack)->next)
		return ;
	
	first = *stack;
	second = first->next;

	// 1. Меняем указатель 'next' у первого (он теперь указывает на 3-й элемент)
	first->next = second->next;
	
	// 2. Если 3-й элемент существует, его 'prev' должен указывать на 'first'
	if (second->next)
		second->next->prev = first;
	
	// 3. Настраиваем связи между первым и вторым
	second->prev = NULL;      // 'second' станет головой, у него нет prev
	second->next = first;     // После 'second' идет 'first'
	first->prev = second;     // Перед 'first' стоит 'second'

	// 4. Обновляем голову стека
	*stack = second;
}

/*
** Внутренняя функция PUSH.
** Берет верхний элемент из SRC и ставит его на верх DEST.
*/
static void	push_stack(t_stack **src, t_stack **dest)
{
	t_stack	*node_to_push;

	// Если источник пуст, перекладывать нечего
	if (!*src)
		return ;
	
	// --- ИЗВЛЕЧЕНИЕ ИЗ ИСТОЧНИКА ---
	node_to_push = *src;
	*src = node_to_push->next; // Сдвигаем голову источника вниз
	
	if (*src)
		(*src)->prev = NULL;   // Новая голова источника теряет связь с ушедшим узлом
	
	// --- ВСТАВКА В ПРИЕМНИК ---
	node_to_push->prev = NULL; // Узлу, который станет головой, prev не нужен
	
	// Если приемник пуст
	if (!*dest)
	{
		*dest = node_to_push;
		node_to_push->next = NULL;
	}
	else
	{
		node_to_push->next = *dest; // Старая голова приемника становится второй
		(*dest)->prev = node_to_push; // Привязываем старую голову к новой
		*dest = node_to_push;       // Обновляем голову приемника
	}
}

// --- КОМАНДЫ ДЛЯ PUSH SWAP ---

void	sa(t_stack **a)
{
	swap_stack(a);
	write(1, "sa\n", 3);
}

void	sb(t_stack **b)
{
	swap_stack(b);
	write(1, "sb\n", 3);
}

void	ss(t_stack **a, t_stack **b)
{
	swap_stack(a);
	swap_stack(b);
	write(1, "ss\n", 3);
}

void	pa(t_stack **a, t_stack **b)
{
	// push a: берет из b, кладет в a
	push_stack(b, a);
	write(1, "pa\n", 3);
}

void	pb(t_stack **a, t_stack **b)
{
	// push b: берет из a, кладет в b
	push_stack(a, b);
	write(1, "pb\n", 3);
}
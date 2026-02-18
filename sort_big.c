#include "push_swap.h"

/*
** Находит позицию максимального индекса в стеке.
** Нужно для фазы возврата элементов из B в A.
*/
static int	get_max_pos(t_stack *stack)
{
	int	max;
	int	max_pos;
	int	i;

	max = -1; // Индексы не могут быть отрицательными
	max_pos = 0;
	i = 0;
	while (stack)
	{
		if (stack->index > max)
		{
			max = stack->index;
			max_pos = i;
		}
		stack = stack->next;
		i++;
	}
	return (max_pos);
}

/*
** Основной алгоритм для больших стеков (N > 5).
** Фаза 1: Перекидываем из A в B "кусками" (Window).
** Фаза 2: Возвращаем из B в A строго по порядку (Max -> Min).
*/
void	sort_big(t_stack **a, t_stack **b)
{
	int	counter; // Текущий порог для переброса
	int	window;  // Размер окна (сколько чисел рассматриваем за раз)
	int	size;

	size = stack_size(*a);
	// Подбираем окно: 15 для сотни, 30 для пятисот (эмпирические числа)
	if (size <= 100)
		window = 15;
	else
		window = 30;
	
	counter = 0;
	// ФАЗА 1: Опустошаем А
	while (*a)
	{
		// Если число попадает в нижнюю границу окна — просто кидаем в B
		if ((*a)->index <= counter)
		{
			pb(a, b);
			counter++;
		}
		// Если число попадает в верхнюю границу — кидаем и крутим B (создаем форму)
		else if ((*a)->index <= counter + window)
		{
			pb(a, b);
			rb(b); // Отправляем в низ стека B
			counter++;
		}
		// Если число слишком большое — крутим A, ищем поменьше
		else
			ra(a);
	}

	// ФАЗА 2: Возвращаем всё обратно
	while (*b)
	{
		int max_pos = get_max_pos(*b);
		int current_size = stack_size(*b);

		// Если максимальный элемент ближе к верху — крутим вверх (rb)
		if (max_pos <= current_size / 2)
		{
			while (max_pos-- > 0)
				rb(b);
		}
		// Если ближе к низу — крутим вниз (rrb)
		else
		{
			while (current_size - max_pos++ > 0)
				rrb(b);
		}
		// Максимум на вершине -> возвращаем домой
		pa(a, b);
	}
}
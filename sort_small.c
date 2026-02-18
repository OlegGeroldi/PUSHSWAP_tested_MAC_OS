#include "push_swap.h"

/*
** Находит позицию минимального числа в стеке.
** Возвращает индекс узла (0 - голова, 1 - следующий...).
*/
static int	get_min_pos(t_stack *stack)
{
	int		i;
	int		min;
	int		min_pos;

	i = 0;
	min_pos = 0;
	min = 2147483647; // MAX_INT как стартовое значение
	if (!stack)
		return (-1);
	while (stack)
	{
		if (stack->value < min)
		{
			min = stack->value;
			min_pos = i;
		}
		stack = stack->next;
		i++;
	}
	return (min_pos);
}

/*
** Жесткая сортировка 3 чисел.
** Максимум 2 операции.
** Логика: ставим самое большое число вниз, а потом (если надо) меняем верхушку.
*/
void	sort_three(t_stack **a)
{
	t_stack	*head;
	int		n1; // Верхнее
	int		n2; // Среднее
	int		n3; // Нижнее

	head = *a;
	n1 = head->value;
	n2 = head->next->value;
	n3 = head->next->next->value;

	// Если самое большое число стоит ПЕРВЫМ (3 1 2) -> крутим вниз (ra)
	if (n1 > n2 && n1 > n3)
		ra(a);
	// Если самое большое число стоит ВТОРЫМ (1 3 2 или 2 3 1) -> крутим обратно (rra)
	else if (n2 > n1 && n2 > n3)
		rra(a);
	
	// Теперь самое большое число точно внизу (случаи: 1 2 3 или 2 1 3).
	// Проверяем только первые два. Если они не по порядку -> меняем (sa).
	if ((*a)->value > (*a)->next->value)
		sa(a);
}

/*
** Сортировка 4 или 5 чисел.
** Выкидываем минимумы в B, сортируем тройку, возвращаем обратно.
*/
void	sort_five(t_stack **a, t_stack **b)
{
	int	size;
	int	min_pos;

	size = stack_size(*a);
	// Пока в стеке A больше 3 элементов (т.е. 4 или 5)
	while (size > 3)
	{
		min_pos = get_min_pos(*a);
		
		// ОПТИМИЗАЦИЯ ПУТИ:
		// Если минимум в первой половине стека — крутим ra (вверх).
		// Если во второй — крутим rra (вниз).
		if (min_pos <= size / 2)
		{
			while (min_pos-- > 0)
				ra(a);
		}
		else
		{
			while (size - min_pos++ > 0)
				rra(a);
		}
		// Минимум теперь на вершине A -> пушим в B
		pb(a, b);
		size--;
	}
	// Оставшиеся 3 числа сортируем алгоритмом sort_three
	sort_three(a);
	
	// Возвращаем выкинутые минимумы (они встанут первыми, т.к. были самыми маленькими)
	while (*b)
		pa(a, b);
}
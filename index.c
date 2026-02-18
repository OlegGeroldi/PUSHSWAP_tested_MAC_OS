#include "push_swap.h"

/*
** Вспомогательная функция для qsort.
** Сравнивает два int.
*/
static int	compare_ints(const void *a, const void *b)
{
	return (*(int *)a - *(int *)b);
}

/*
** Индексация стека.
** 1. Создает массив.
** 2. Копирует туда все значения из стека.
** 3. Сортирует массив.
** 4. Проходится по стеку и назначает индексы (где 0 — самое маленькое число).
*/
void	fill_index(t_stack *a)
{
	int		*array;
	int		size;
	int		i;
	t_stack	*tmp;

	size = stack_size(a);
	array = malloc(sizeof(int) * size);
	if (!array)
		error_exit(&a, NULL); // Если malloc не сработал — аварийный выход

	// Копируем значения
	tmp = a;
	i = 0;
	while (tmp)
	{
		array[i++] = tmp->value;
		tmp = tmp->next;
	}

	// Сортируем массив (стандартная быстрая сортировка)
	qsort(array, size, sizeof(int), compare_ints);

	// Раздаем индексы
	tmp = a;
	while (tmp)
	{
		i = 0;
		while (i < size)
		{
			if (tmp->value == array[i])
			{
				tmp->index = i;
				break ;
			}
			i++;
		}
		tmp = tmp->next;
	}
	// ВАЖНО: Освобождаем массив, иначе будет утечка памяти!
	free(array);
}


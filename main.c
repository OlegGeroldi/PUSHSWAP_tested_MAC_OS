#include "push_swap.h"

/*
** Проверка, отсортирован ли стек.
** Возвращает 1, если да (делать ничего не надо).
** Возвращает 0, если нет (надо сортировать).
*/
static int	is_sorted(t_stack *stack)
{
	while (stack && stack->next)
	{
		if (stack->value > stack->next->value)
			return (0);
		stack = stack->next;
	}
	return (1);
}

/*
** Вспомогательная функция для парсинга.
** Выбирает источник аргументов:
** - Если argc == 2: разбиваем строку split-ом.
** - Если argc > 2: берем аргументы напрямую из argv.
*/
static char	**parse_args(int argc, char **argv)
{
	char	**args;

	if (argc == 2)
		args = ft_split(argv[1], ' ');
	else
		args = argv + 1; // Сдвигаем указатель, пропуская имя программы
	return (args);
}

int	main(int argc, char **argv)
{
	t_stack	*a;
	t_stack	*b;
	char	**args;
	int		i;
	long	val;

	a = NULL;
	b = NULL;
	if (argc < 2)
		return (0);
	
	args = parse_args(argc, argv);
	i = 0;
	while (args[i])
	{
		// ft_atoi_ps сама вызовет error_exit при ошибке символов или переполнении
		val = ft_atoi_ps(args[i], &a, &b);
		// Проверка на дубликаты
		if (check_dup(a, (int)val))
			error_exit(&a, &b); // Тут есть микро-лик args, но при Error это допустимо
		ft_lstadd_back(&a, ft_lstnew_ps((int)val));
		i++;
	}
	// Если мы использовали split (argc == 2), нужно очистить массив строк
	if (argc == 2)
		free_split(args);

	// Если стек пуст или уже отсортирован — выходим
	if (!a || is_sorted(a))
	{
		free_stack(&a);
		free_stack(&b);
		return (0);
	}

	// Индексация (ОБЯЗАТЕЛЬНО перед сортировкой)
	fill_index(a);

	// Выбор алгоритма
	if (stack_size(a) == 2)
		sa(&a);
	else if (stack_size(a) == 3)
		sort_three(&a);
	else if (stack_size(a) <= 5)
		sort_five(&a, &b);
	else
		sort_big(&a, &b);

	// Финальная уборка
	free_stack(&a);
	free_stack(&b);
	return (0);
}
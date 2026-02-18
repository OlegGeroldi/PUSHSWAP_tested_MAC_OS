#include "push_swap.h"

/*
** Функция аварийного выхода.
** 1. Освобождает память обоих стеков (если они существуют).
** 2. Пишет "Error" в поток ошибок (дескриптор 2).
** 3. Завершает программу с кодом 1.
*/
void	error_exit(t_stack **a, t_stack **b)
{
	if (a)
		free_stack(a);
	if (b)
		free_stack(b);
	write(2, "Error\n", 6);
	exit(1);
}

/*
** Проверка на дубликаты.
** Пробегает по уже созданному стеку 'a' и ищет число 'n'.
** Возвращает 1, если число уже есть, иначе 0.
*/
int	check_dup(t_stack *a, int n)
{
	if (!a)
		return (0);
	while (a)
	{
		if (a->value == n)
			return (1);
		a = a->next;
	}
	return (0);
}

/*
** Умный ATOI (ASCII to Integer).
** Отличия от стандартного:
** 1. Принимает стеки 'a' и 'b' для очистки в случае ошибки.
** 2. Проверяет, является ли строка числом (нет ли букв).
** 3. Проверяет переполнение (INT_MAX / INT_MIN).
** 4. Если что-то не так — вызывает error_exit.
*/
long	ft_atoi_ps(const char *str, t_stack **a, t_stack **b)
{
	long	res;
	int		sign;
	int		i;

	res = 0;
	sign = 1;
	i = 0;
	// Пропуск пробелов (на всякий случай, хотя argv обычно обрезан)
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	// Обработка знака
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	// ЗАЩИТА: Если строка была просто "-" или "+", или пустая
	if (!str[i])
		error_exit(a, b);
	// Цикл по цифрам
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9') // Если встретили не цифру
			error_exit(a, b);
		res = res * 10 + (str[i] - '0');
		// ПРОВЕРКА OVERFLOW: Сразу проверяем выход за границы int
		if ((res * sign) > 2147483647 || (res * sign) < -2147483648)
			error_exit(a, b);
		i++;
	}
	return (res * sign);
}

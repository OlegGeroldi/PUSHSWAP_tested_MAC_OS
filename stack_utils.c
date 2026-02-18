#include "push_swap.h"

/*
** Создает новый узел стека.
** Инициализирует value переданным числом, index ставит в -1.
** next и prev обязательно зануляются.
*/
t_stack	*ft_lstnew_ps(int value)
{
	t_stack	*new;

	new = malloc(sizeof(t_stack));
	if (!new)
		return (NULL);
	new->value = value;
	new->index = -1;
	new->next = NULL;
	new->prev = NULL;
	return (new);
}

/*
** Возвращает указатель на последний элемент списка.
** Если список пуст, возвращает NULL.
*/
t_stack	*ft_lstlast(t_stack *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next)
		lst = lst->next;
	return (lst);
}

/*
** Добавляет новый узел 'new' в конец списка '*lst'.
** КРИТИЧНО: Правильно настраивает указатель prev для двусвязности.
*/
void	ft_lstadd_back(t_stack **lst, t_stack *new)
{
	t_stack	*last;

	if (!lst || !new)
		return ;
	if (!*lst)
	{
		*lst = new;
		new->prev = NULL;
	}
	else
	{
		last = ft_lstlast(*lst);
		last->next = new;
		new->prev = last; // Привязываем новый хвост к старому
	}
}

/*
** Считает количество элементов в стеке.
*/
int	stack_size(t_stack *lst)
{
	int	count;

	count = 0;
	while (lst)
	{
		count++;
		lst = lst->next;
	}
	return (count);
}

/*
** Полностью очищает стек и освобождает память.
** Защищает от "висячих" указателей, зануляя голову списка в конце.
*/
void	free_stack(t_stack **stack)
{
	t_stack	*tmp;

	if (!stack || !*stack)
		return ;
	while (*stack)
	{
		tmp = (*stack)->next;
		free(*stack);
		*stack = tmp;
	}
	*stack = NULL;
}
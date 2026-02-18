#include "push_swap.h"


static size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	while (s[len])
		len++;
	return (len);
}

/*
** Освобождает память, выделенную под массив строк.
** Сначала удаляет каждую строку, потом сам массив.
*/
void	free_split(char **str)
{
	int	i;

	i = 0;
	if (!str)
		return ;
	while (str[i])
	{
		free(str[i]);
		i++;
	}
	free(str);
}

/*
** Считает количество слов в строке (разделитель 'c').
*/
static int	count_words(char const *s, char c)
{
	int	count;
	int	in_word;

	count = 0;
	in_word = 0;
	while (*s)
	{
		if (*s != c && in_word == 0)
		{
			in_word = 1;
			count++;
		}
		else if (*s == c)
			in_word = 0;
		s++;
	}
	return (count);
}

/*
** Выделяет память и копирует слово из строки.
*/
static char	*word_dup(char const *s, int start, int finish)
{
	char	*word;
	int		i;

	word = malloc((finish - start + 1) * sizeof(char));
	if (!word)
		return (NULL);
	i = 0;
	while (start < finish)
		word[i++] = s[start++];
	word[i] = '\0';
	return (word);
}

/*
** Главная функция split.
** Разбивает строку 's' по разделителю 'c' на массив строк.
** Возвращает массив (char **), который заканчивается NULL.
*/
char	**ft_split(char const *s, char c)
{
	size_t	i;
	size_t	j;
	int		index;
	char	**res;

	res = malloc((count_words(s, c) + 1) * sizeof(char *));
	if (!s || !res)
		return (NULL);
	i = 0;
	j = 0;
	index = -1;
	while (i <= (size_t)ft_strlen(s)) // Используем ft_strlen (надо добавить в utils или сюда)
	{
		if (s[i] != c && index < 0)
			index = i;
		else if ((s[i] == c || i == (size_t)ft_strlen(s)) && index >= 0)
		{
			res[j++] = word_dup(s, index, i);
			index = -1;
		}
		i++;
	}
	res[j] = NULL;
	return (res);
}
#include "get_next_line.h"

int	str_len(char *s)
{
	int	i;

	i = 0;
	while (s && s[i])
		i++;
	return (i);
}

int	find_newline(char *s)
{
	int	i;

	i = 0;
	while (s && s[i])
	{
		if (s[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

int	line_len(char *s)
{
	int	nl;

	nl = find_newline(s);
	if (nl == -1)
		return (str_len(s));
	return (nl + 1);
}

char	*dup_range(char *s, int start, int end)
{
	char	*str;
	int		i;

	str = malloc(end - start + 1);
	if (!str)
		return (NULL);
	i = 0;
	while (start < end)
		str[i++] = s[start++];
	str[i] = '\0';
	return (str);
}

char	*append_buffer(char *stash, char *buffer)
{
	char	*str;
	int		i;
	int		j;

	str = malloc(str_len(stash) + str_len(buffer) + 1);
	if (!str)
	{
		free(stash);
		return (NULL);
	}
	i = 0;
	while (stash && stash[i])
	{
		str[i] = stash[i];
		i++;
	}
	j = 0;
	while (buffer[j])
		str[i++] = buffer[j++];
	str[i] = '\0';
	free(stash);
	return (str);
}

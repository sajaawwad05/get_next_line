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
	int	i;
	int	nL;

	i = 0;
	nL = find_newline(s);
	if (nL == -1)
		return (str_len(s));
	return (nL + 1);
}

char	*dup_range(char *s, int start, int end)
{
	char	*str;
	int	i;

	str = malloc (end - start + 1);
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
	int	i;
	int	j;
	char	*str;

	str = malloc(str_len(stash) + str_len(buffer) + 1);
	if (!str)
	{
		free(stash);
		return (NULL);
	}
	i = 0;
	while (stash && stash[i])
		str[i++] = stash[i++];
	j = 0;
	while (buffer && buffer[j])
	{
		str[i++] = buffer[j];
		j++;
	}
	str[i] = '\0';
	free(stash);
	return (str);
}

static int fill_stash(int fd, char *buffer, char **stash)
{
	int	bytes;

	bytes = read(fd, buffer, BUFFER_SIZE);
	if (bytes < 0)
	{
		free(*stash);
		*stash = NULL;
		return (-1);
	}
	if (bytes == 0)
		return (0);
	buffer[bytes] = '\0';
	*stash = append_buffer(*stash, buffer);
	if (!stash)
		return (-1);
	return (bytes);
} 

static char *read_stash(int fd, char *stash)
{
	int	bytes;
	char	*buffer;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
	{
		free(stash);
		return (NULL);
	}
	buffer[bytes] = '\0';
	bytes = 1;
	while (bytes > 0 && (find_newline(stash) == -1))
		bytes = fill_stash(fd, buffer, &stash);
	free(buffer);
	return (stash);
}

static char *extract_line(char *stash)
{
	if (!stash || !*stash)
		return (NULL);
	return (dup_range(stash, 0, len_line(stash)));
}
static void trim_stash(char **stash, int start)
{
	char	*rest;

	rest = NULL;
	if ((*stash)[start])
		rest = dup_range(*stash, start, str_len(*stash));
	free(*stash);
	*stash = rest;
}



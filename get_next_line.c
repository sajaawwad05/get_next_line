#include "get_next_line.h"

static int	fill_stash(int fd, char *buffer, char **stash)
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
	if (!*stash)
		return (-1);
	return (bytes);
}

static char	*read_and_stash(int fd, char *stash)
{
	char	*buffer;
	int		bytes;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
	{
		free(stash);
		return (NULL);
	}
	bytes = 1;
	while (bytes > 0 && find_newline(stash) == -1)
		bytes = fill_stash(fd, buffer, &stash);
	free(buffer);
	return (stash);
}

static char	*extract_line(char *stash)
{
	if (!stash || !*stash)
		return (NULL);
	return (dup_range(stash, 0, line_len(stash)));
}

static void	trim_stash(char **stash, int start)
{
	char	*rest;

	rest = NULL;
	if ((*stash)[start])
		rest = dup_range(*stash, start, str_len(*stash));
	free(*stash);
	*stash = rest;
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	int			len;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_and_stash(fd, stash);
	line = extract_line(stash);
	if (!line)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	len = line_len(stash);
	trim_stash(&stash, len);
	return (line);
}

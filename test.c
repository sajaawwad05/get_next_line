
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 4
#endif


int find_newline(char *stash)
{
	int	i;

	i = 0;
	while (stash[i])
	{
		if (stash[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}
char *append_buffer(char *stash, char *buffer)
{
	char *str;
	int	i;
	int	j;

	i = 0;
	j = 0;

	while (stash[i])
		i++;
	while (buffer[j])
		j++;
	str = malloc (i + j + 1);
	if (!str)
		return (NULL);

	i = 0;
	j = 0;
	while (stash[i])
	{
		str[i] = stash[i];
		i++;
	}
	while (buffer[j])
	{
		str[i + j] = buffer[j];
		j++;
	}
	str[i + j] = '\0';
	return (str);
}

char *read_and_stash(int fd, char *stash)
{
	char buffer[BUFFER_SIZE + 1];
	char	*new_stash;
	int bytes;

	while (find_newline(stash) == -1)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
			return (NULL);
		if (bytes == 0)
			return (break);
		buffer[bytes] = '\0';
		new_stash = append_buffer(stash, buffer);
		if (!new_stash)
			return (NULL);
		free(stash);
		stash = new_stash;
	}
	return (stash);
}

char *extract_line(char **stash)
{
	int	i;
	int	index;
	char	*line;
	char	*rem_line;

	if (!stash)
		return (NULL);
	index = find_newline(*stash);
	line = malloc(index + 1);
	if (!line)
		return (NULL);

	i = 0
	while(i =< index)
	{
		line[i] = stash[i];
		i++;
	}
	i = 0
	while (stash[i])
		i++;
	rem_line = malloc (i - index);
	if (!rem _line)
		return (NULL);
	while (index =< i)
	{
		rem_line[index + 1] = stash[index];
		index++;
	}
	free(stash);
	*stash = rem_line;
}

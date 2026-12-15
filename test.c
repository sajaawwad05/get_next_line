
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
	int bytes;

	while (bytes = read(fd, buffer, BUFFER_SIZE) > 0)
	{
		if (find_newline(stash) >= 0)
			return (stash);
		if (bytes == -1)
			return (NULL);
		if (bytes == 0)
			return (stash);
		buffer[bytes] = '\0';
		while (find_newline(stash) != -1 || bytes != 0)
			append_buffer(stash, buffer);
		return (stash);

	}
}


int main(void)
{
    int fd;
    char buffer[BUFFER_SIZE + 1];
    char *stash;
    int bytes;

    fd = open("test.txt", O_RDONLY);
    if (fd < 0)
        return (1);

    while ((bytes = read(fd, buffer, BUFFER_SIZE)) > 0)
    {
        buffer[bytes] = '\0';
	stash = buffer;
        printf("%s\n", buffer);
    }

    close(fd);
    return (0);
}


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

char *read_and_stash(int fd, char *stash)
{
	char buffer[BUFFER_SIZE + 1];
	int bytes;
	int i;

	bytes = read(fd, buffer, BUFFER_SIZE);
	if (bytes < 0)
		return (NULL);
	if (bytes == 0)
		return (*stash);
	buffer[bytes] = '\0';
	i = 0;
	while (stash[i])
		i++;
	bytes = 0;
	while (buffer[bytes])
	{
		stash[i] = buffer[bytes];
		if (find_newline(stash) >= 0)
			return (&stash);
		return (NULL);
		bytes++;
	}
	return (stash);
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

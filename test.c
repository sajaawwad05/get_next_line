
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
			return stash[i];
		i++;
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

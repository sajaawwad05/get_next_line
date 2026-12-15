
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 4
#endif

int static counter (int bytes)
{
	int static count;
	count = 0;
	while (bytes >= 0)
	{
		bytes--;
		count++;
	}
	return count;
}
int main(void)
{
    int fd;
    char buffer[BUFFER_SIZE + 1];
    int bytes;

    fd = open("test.txt", O_RDONLY);
    if (fd < 0)
        return (1);

    while ((bytes = read(fd, buffer, BUFFER_SIZE)) > 0)
    {
        buffer[bytes] = '\0';
	printf("%d\n", counter(bytes));
        printf("%s\n", buffer);
    }
    //printf("%d\n",counter(bytes));

    close(fd);
    return (0);
}

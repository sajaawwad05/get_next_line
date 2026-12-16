#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

char	*get_next_line(int fd);
int		str_len(char *s);
int		find_newline(char *s);
int		line_len(char *s);
char	*dup_range(char *s, int start, int end);
char	*append_buffer(char *stash, char *buffer);

#endif

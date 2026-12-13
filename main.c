#include <fcntl.h>
#include <stdio.h>
#include "get_next_line_bonus.h"

int	main(void)
{
	int		fd1 = open("a.txt", O_RDONLY);
	int		fd2 = open("b.txt", O_RDONLY);
	char	*l;

	l = get_next_line(fd1); printf("fd1: %s", l); free(l);
	l = get_next_line(fd2); printf("fd2: %s", l); free(l);
	l = get_next_line(fd1); printf("fd1: %s", l); free(l);
	l = get_next_line(fd2); printf("fd2: %s", l); free(l);
	close(fd1);
	close(fd2);
	return (0);
}
#include "ft_nm.h"
#include <unistd.h>

void	ft_puthex_u64_fd(uint64_t value, int width, int fd)
{
	char	buf[16];
	char	hex[] = "0123456789abcdef";
	int		i;

	i = width - 1;
	while (i >= 0)
	{
		buf[i] = hex[value & 0xF];
		value >>= 4;
		i--;
	}
	write(fd, buf, (size_t)width);
}

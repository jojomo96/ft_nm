#include "ft_nm.h"
#include <errno.h>
#include <string.h>

int	ft_error_errno(const char *prefix, const char *path)
{
	ft_putstr_fd(prefix, 2);
	if (path != NULL)
	{
		ft_putstr_fd(": ", 2);
		ft_putstr_fd(path, 2);
	}
	ft_putstr_fd(": ", 2);
	ft_putstr_fd(strerror(errno), 2);
	ft_putstr_fd("\n", 2);
	return (FT_NM_KO);
}

int	ft_error_msg(const char *msg, const char *path)
{
	ft_putstr_fd(msg, 2);
	if (path != NULL)
	{
		ft_putstr_fd(": ", 2);
		ft_putstr_fd(path, 2);
	}
	ft_putstr_fd("\n", 2);
	return (FT_NM_KO);
}

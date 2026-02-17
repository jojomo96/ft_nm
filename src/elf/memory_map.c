#include "ft_nm.h"
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

int	ft_map_file(const char *path, t_map *map)
{
	int			fd;
	struct stat	st;

	map->addr = NULL;
	map->size = 0;
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (ft_error_errno("ft_nm: open", path));
	if (fstat(fd, &st) != 0)
	{
		close(fd);
		return (ft_error_errno("ft_nm: fstat", path));
	}
	if (st.st_size <= 0)
	{
		close(fd);
		return (ft_error_msg("ft_nm: file is empty", path));
	}
	map->size = (size_t)st.st_size;
	map->addr = mmap(NULL, map->size, PROT_READ, MAP_PRIVATE, fd, 0);
	close(fd);
	if (map->addr == MAP_FAILED)
	{
		map->addr = NULL;
		map->size = 0;
		return (ft_error_errno("ft_nm: mmap", path));
	}
	return (FT_NM_OK);
}

void	ft_unmap_file(t_map *map)
{
	if (map->addr != NULL && map->size > 0)
		munmap(map->addr, map->size);
	map->addr = NULL;
	map->size = 0;
}

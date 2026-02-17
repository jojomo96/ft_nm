#ifndef FT_NM_H
# define FT_NM_H

# include <elf.h>
# include <stddef.h>
# include <stdint.h>

# define FT_NM_OK 0
# define FT_NM_KO 1

typedef struct s_map
{
	void	*addr;
	size_t	size;
}t_map;

int		ft_nm_run(const char *path, int print_name);
int		ft_map_file(const char *path, t_map *map);
void		ft_unmap_file(t_map *map);
int		ft_elf_validate_ident(const t_map *map, unsigned char *class_out);

void		ft_putstr_fd(const char *s, int fd);
void		ft_puthex_u64_fd(uint64_t value, int width, int fd);
int		ft_error_errno(const char *prefix, const char *path);
int		ft_error_msg(const char *msg, const char *path);

#endif

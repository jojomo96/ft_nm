#include "ft_nm.h"

static int	ft_nm_print_header(const char *path, int print_name)
{
	if (!print_name)
		return (FT_NM_OK);
	ft_putstr_fd("\n", 1);
	ft_putstr_fd(path, 1);
	ft_putstr_fd(":\n", 1);
	return (FT_NM_OK);
}

static int	ft_nm_dispatch_elf(const t_map *map, unsigned char elf_class)
{
	(void)map;
	(void)elf_class;
	/*
	 * TODO:
	 * - parse section headers safely
	 * - locate .symtab/.strtab and .dynsym/.dynstr
	 * - build symbol list
	 * - sort like `nm` default order
	 * - print symbols with exact spacing and symbol type letters
	 */
	ft_error_msg("ft_nm: TODO: ELF symbol parsing not implemented", NULL);
	return (FT_NM_KO);
}

int	ft_nm_run(const char *path, int print_name)
{
	t_map			map;
	unsigned char	elf_class;
	int			ret;

	if (ft_nm_print_header(path, print_name) != FT_NM_OK)
		return (FT_NM_KO);
	if (ft_map_file(path, &map) != FT_NM_OK)
		return (FT_NM_KO);
	ret = ft_elf_validate_ident(&map, &elf_class);
	if (ret == FT_NM_OK)
		ret = ft_nm_dispatch_elf(&map, elf_class);
	ft_unmap_file(&map);
	return (ret);
}

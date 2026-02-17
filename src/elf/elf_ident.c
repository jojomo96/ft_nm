#include "ft_nm.h"

int	ft_elf_validate_ident(const t_map *map, unsigned char *class_out)
{
	unsigned char	*ident;

	if (map == NULL || map->addr == NULL || map->size < EI_NIDENT)
		return (ft_error_msg("ft_nm: file too small", NULL));
	ident = (unsigned char *)map->addr;
	if (ident[EI_MAG0] != ELFMAG0 || ident[EI_MAG1] != ELFMAG1
		|| ident[EI_MAG2] != ELFMAG2 || ident[EI_MAG3] != ELFMAG3)
		return (ft_error_msg("ft_nm: file format not recognized", NULL));
	if (ident[EI_CLASS] != ELFCLASS32 && ident[EI_CLASS] != ELFCLASS64)
		return (ft_error_msg("ft_nm: unsupported ELF class", NULL));
	if (ident[EI_DATA] != ELFDATA2LSB)
		return (ft_error_msg("ft_nm: unsupported endianness", NULL));
	*class_out = ident[EI_CLASS];
	return (FT_NM_OK);
}

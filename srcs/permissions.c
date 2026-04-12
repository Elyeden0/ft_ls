#include "ft_ls.h"

static char	get_file_type(mode_t mode)
{
	if (S_ISDIR(mode))
		return ('d');
	if (S_ISLNK(mode))
		return ('l');
	if (S_ISCHR(mode))
		return ('c');
	if (S_ISBLK(mode))
		return ('b');
	if (S_ISFIFO(mode))
		return ('p');
	if (S_ISSOCK(mode))
		return ('s');
	return ('-');
}

static void	set_special_bits(mode_t mode, char *perm)
{
	if (mode & S_ISUID)
	{
		if (perm[3] == 'x')
			perm[3] = 's';
		else
			perm[3] = 'S';
	}
	if (mode & S_ISGID)
	{
		if (perm[6] == 'x')
			perm[6] = 's';
		else
			perm[6] = 'S';
	}
	if (mode & S_ISVTX)
	{
		if (perm[9] == 'x')
			perm[9] = 't';
		else
			perm[9] = 'T';
	}
}

void	get_permissions(mode_t mode, char *perm)
{
	perm[0] = get_file_type(mode);
	perm[1] = (mode & S_IRUSR) ? 'r' : '-';
	perm[2] = (mode & S_IWUSR) ? 'w' : '-';
	perm[3] = (mode & S_IXUSR) ? 'x' : '-';
	perm[4] = (mode & S_IRGRP) ? 'r' : '-';
	perm[5] = (mode & S_IWGRP) ? 'w' : '-';
	perm[6] = (mode & S_IXGRP) ? 'x' : '-';
	perm[7] = (mode & S_IROTH) ? 'r' : '-';
	perm[8] = (mode & S_IWOTH) ? 'w' : '-';
	perm[9] = (mode & S_IXOTH) ? 'x' : '-';
	perm[10] = '\0';
	set_special_bits(mode, perm);
}

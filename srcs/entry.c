#include "ft_ls.h"

static char	*resolve_owner(uid_t uid)
{
	struct passwd	*pw;

	pw = getpwuid(uid);
	if (pw)
		return (ft_strdup(pw->pw_name));
	return (ft_itoa(uid));
}

static char	*resolve_group(gid_t gid)
{
	struct group	*gr;

	gr = getgrgid(gid);
	if (gr)
		return (ft_strdup(gr->gr_name));
	return (ft_itoa(gid));
}

static char	*resolve_link(char *path, mode_t mode)
{
	char	buf[1024];
	int		len;

	if (!S_ISLNK(mode))
		return (NULL);
	len = readlink(path, buf, sizeof(buf) - 1);
	if (len < 0)
		return (NULL);
	buf[len] = '\0';
	return (ft_strdup(buf));
}

t_entry	*create_entry(char *name, char *dir_path)
{
	t_entry	*entry;

	entry = ft_malloc(sizeof(t_entry));
	if (!entry)
		return (NULL);
	entry->name = ft_strdup(name);
	entry->path = path_join(dir_path, name);
	if (lstat(entry->path, &entry->st) < 0)
	{
		print_error(name, "cannot access");
		return (NULL);
	}
	entry->owner = resolve_owner(entry->st.st_uid);
	entry->group = resolve_group(entry->st.st_gid);
	entry->link_target = resolve_link(entry->path, entry->st.st_mode);
	entry->has_xattr = 0;
	return (entry);
}

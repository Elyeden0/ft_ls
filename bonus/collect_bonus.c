#include "ft_ls_bonus.h"

static int	should_skip_bonus(char *name, t_options_bonus *opts)
{
	if (opts->flag_a)
		return (0);
	if (opts->flag_A)
	{
		if (ft_strcmp(name, ".") == 0 || ft_strcmp(name, "..") == 0)
			return (1);
		return (0);
	}
	if (name[0] == '.')
		return (1);
	return (0);
}

static void	add_entry_bonus(t_list **entries, char *name, char *path)
{
	t_entry	*entry;
	t_list	*node;

	entry = create_entry(name, path);
	if (!entry)
		return ;
	node = ft_lstnew(entry);
	if (!node)
		return ;
	ft_lstadd_back(entries, node);
}

t_list	*collect_entries_bonus(char *path, t_options_bonus *opts)
{
	DIR				*dir;
	struct dirent	*dent;
	t_list			*entries;

	entries = NULL;
	dir = opendir(path);
	if (!dir)
	{
		print_error(path, "cannot open directory");
		return (NULL);
	}
	dent = readdir(dir);
	while (dent)
	{
		if (!should_skip_bonus(dent->d_name, opts))
			add_entry_bonus(&entries, dent->d_name, path);
		dent = readdir(dir);
	}
	closedir(dir);
	return (entries);
}

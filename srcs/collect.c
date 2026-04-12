#include "ft_ls.h"

static int	should_skip(char *name, t_options *opts)
{
	if (name[0] == '.' && !opts->flag_a)
		return (1);
	return (0);
}

static void	add_entry(t_list **entries, char *name, char *path)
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

t_list	*collect_entries(char *path, t_options *opts)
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
		if (!should_skip(dent->d_name, opts))
			add_entry(&entries, dent->d_name, path);
		dent = readdir(dir);
	}
	closedir(dir);
	return (entries);
}

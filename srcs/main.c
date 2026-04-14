#include "ft_ls.h"

int	g_status = 0;

static void	recurse_dirs(t_list *entries, t_options *opts)
{
	t_list	*cur;
	t_entry	*entry;

	cur = entries;
	while (cur)
	{
		entry = (t_entry *)cur->content;
		if (S_ISDIR(entry->st.st_mode)
			&& ft_strcmp(entry->name, ".") != 0
			&& ft_strcmp(entry->name, "..") != 0)
		{
			ft_printf("\n");
			process_dir(entry->path, opts, 1);
		}
		cur = cur->next;
	}
}

void	process_dir(char *path, t_options *opts, int header)
{
	t_list	*entries;

	if (header)
		ft_printf("%s:\n", path);
	errno = 0;
	entries = collect_entries(path, opts);
	if (!entries && errno != 0)
	{
		g_status = 2;
		return ;
	}
	entries = sort_entries(entries, opts);
	display_entries(entries, opts, 1);
	if (opts->flag_R)
		recurse_dirs(entries, opts);
}

static char	*resolve_owner_main(uid_t uid)
{
	struct passwd	*pw;

	pw = getpwuid(uid);
	if (pw)
		return (ft_strdup(pw->pw_name));
	return (ft_itoa(uid));
}

static char	*resolve_group_main(gid_t gid)
{
	struct group	*gr;

	gr = getgrgid(gid);
	if (gr)
		return (ft_strdup(gr->gr_name));
	return (ft_itoa(gid));
}

static char	*resolve_link_main(char *path, mode_t mode)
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

static t_entry	*create_file_entry(char *path, struct stat *st)
{
	t_entry	*entry;

	entry = ft_malloc(sizeof(t_entry));
	if (!entry)
		return (NULL);
	entry->name = ft_strdup(path);
	entry->path = ft_strdup(path);
	entry->st = *st;
	entry->owner = resolve_owner_main(st->st_uid);
	entry->group = resolve_group_main(st->st_gid);
	entry->link_target = resolve_link_main(path, st->st_mode);
	entry->has_xattr = 0;
	return (entry);
}

static int	is_dir_target(char *path, struct stat *st, t_options *opts)
{
	struct stat	st2;

	if (S_ISDIR(st->st_mode))
		return (1);
	if (S_ISLNK(st->st_mode) && !opts->flag_l)
	{
		if (stat(path, &st2) == 0 && S_ISDIR(st2.st_mode))
			return (1);
	}
	return (0);
}

static void	separate_targets(t_list *targets, t_list **files,
	t_list **dirs, t_options *opts)
{
	struct stat	st;
	char		*path;

	while (targets)
	{
		path = (char *)targets->content;
		if (lstat(path, &st) < 0)
		{
			print_error(path, "cannot access");
			g_status = 2;
		}
		else if (is_dir_target(path, &st, opts))
			ft_lstadd_back(dirs, ft_lstnew(ft_strdup(path)));
		else
			ft_lstadd_back(files, ft_lstnew(create_file_entry(path, &st)));
		targets = targets->next;
	}
}

static void	sort_dir_targets(t_list **dirs)
{
	t_list	*i;
	t_list	*j;
	void	*tmp;

	i = *dirs;
	while (i)
	{
		j = i->next;
		while (j)
		{
			if (ft_strcmp((char *)i->content, (char *)j->content) > 0)
			{
				tmp = i->content;
				i->content = j->content;
				j->content = tmp;
			}
			j = j->next;
		}
		i = i->next;
	}
}

static void	process_dirs(t_list *dirs, t_options *opts, int multi)
{
	char	*path;

	while (dirs)
	{
		path = (char *)dirs->content;
		process_dir(path, opts, multi);
		if (dirs->next)
			ft_printf("\n");
		dirs = dirs->next;
	}
}

static void	widen_fmt_with_dirs(t_format *fmt, t_list *dirs)
{
	struct stat	st;
	int			w;

	while (dirs)
	{
		if (lstat((char *)dirs->content, &st) == 0)
		{
			w = num_len((long)st.st_size);
			if (w > fmt->size_width)
				fmt->size_width = w;
			w = num_len((long)st.st_nlink);
			if (w > fmt->nlink_width)
				fmt->nlink_width = w;
		}
		dirs = dirs->next;
	}
}

static void	display_files_with_dirs(t_list *files, t_list *dirs)
{
	t_format	fmt;
	t_list		*cur;

	fmt = compute_format(files);
	widen_fmt_with_dirs(&fmt, dirs);
	cur = files;
	while (cur)
	{
		print_entry_long((t_entry *)cur->content, &fmt, 0);
		cur = cur->next;
	}
}

int	main(int argc, char **argv)
{
	t_options	opts;
	t_list		*targets;
	t_list		*files;
	t_list		*dirs;
	int			multi;

	get_garbage_table();
	ft_bzero(&opts, sizeof(opts));
	targets = NULL;
	files = NULL;
	dirs = NULL;
	if (parse_args(argc, argv, &opts, &targets) < 0)
	{
		ft_free_all();
		return (2);
	}
	if (!targets)
		ft_lstadd_back(&dirs, ft_lstnew(ft_strdup(".")));
	else
		separate_targets(targets, &files, &dirs, &opts);
	sort_dir_targets(&dirs);
	multi = (files && dirs) || (dirs && dirs->next) || opts.flag_R;
	if (files)
	{
		files = sort_entries(files, &opts);
		if (opts.flag_l && dirs)
			display_files_with_dirs(files, dirs);
		else
			display_entries(files, &opts, 0);
		if (dirs)
			ft_printf("\n");
	}
	process_dirs(dirs, &opts, multi);
	ft_free_all();
	return (g_status);
}

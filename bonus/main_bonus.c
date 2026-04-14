#include "ft_ls_bonus.h"

int	g_status = 0;

static void	recurse_dirs_bonus(t_list *entries, t_options_bonus *opts)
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
			process_dir_bonus(entry->path, opts, 1);
		}
		cur = cur->next;
	}
}

void	process_dir_bonus(char *path, t_options_bonus *opts, int header)
{
	t_list	*entries;

	if (header)
		ft_printf("%s:\n", path);
	errno = 0;
	entries = collect_entries_bonus(path, opts);
	if (!entries && errno != 0)
	{
		g_status = 2;
		return ;
	}
	entries = sort_entries_bonus(entries, opts);
	display_entries_bonus(entries, opts, 1);
	if (opts->flag_R)
		recurse_dirs_bonus(entries, opts);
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

static t_entry	*create_file_entry_bonus(char *path, struct stat *st)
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

static int	is_dir_target_bonus(char *path, struct stat *st,
	t_options_bonus *opts)
{
	struct stat	st2;

	if (opts->flag_d)
		return (0);
	if (S_ISDIR(st->st_mode))
		return (1);
	if (S_ISLNK(st->st_mode) && !opts->flag_l)
	{
		if (stat(path, &st2) == 0 && S_ISDIR(st2.st_mode))
			return (1);
	}
	return (0);
}

static void	separate_targets_bonus(t_list *targets, t_list **files,
	t_list **dirs, t_options_bonus *opts)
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
		else if (is_dir_target_bonus(path, &st, opts))
			ft_lstadd_back(dirs, ft_lstnew(ft_strdup(path)));
		else
			ft_lstadd_back(files,
				ft_lstnew(create_file_entry_bonus(path, &st)));
		targets = targets->next;
	}
}

static void	sort_dir_targets_bonus(t_list **dirs)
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

static void	process_dirs_bonus(t_list *dirs, t_options_bonus *opts, int multi)
{
	char	*path;

	while (dirs)
	{
		path = (char *)dirs->content;
		process_dir_bonus(path, opts, multi);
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

static void	display_files_dirs_bonus(t_list *files, t_list *dirs,
	t_options_bonus *opts)
{
	t_format	fmt;
	t_list		*cur;

	fmt = compute_format(files);
	widen_fmt_with_dirs(&fmt, dirs);
	cur = files;
	while (cur)
	{
		print_entry_long((t_entry *)cur->content, &fmt, opts->flag_G);
		cur = cur->next;
	}
}

static void	handle_files_bonus(t_list *files, t_list *dirs,
	t_options_bonus *opts)
{
	files = sort_entries_bonus(files, opts);
	if (opts->flag_l && dirs)
		display_files_dirs_bonus(files, dirs, opts);
	else
		display_entries_bonus(files, opts, 0);
	if (dirs)
		ft_printf("\n");
}

int	main(int argc, char **argv)
{
	t_options_bonus	opts;
	t_list			*targets;
	t_list			*files;
	t_list			*dirs;
	int				multi;

	get_garbage_table();
	ft_bzero(&opts, sizeof(opts));
	targets = NULL;
	files = NULL;
	dirs = NULL;
	if (parse_args_bonus(argc, argv, &opts, &targets) < 0)
	{
		ft_free_all();
		return (2);
	}
	if (!targets)
	{
		if (opts.flag_d)
		{
			ft_lstadd_back(&targets, ft_lstnew(ft_strdup(".")));
			separate_targets_bonus(targets, &files, &dirs, &opts);
		}
		else
			ft_lstadd_back(&dirs, ft_lstnew(ft_strdup(".")));
	}
	else
		separate_targets_bonus(targets, &files, &dirs, &opts);
	sort_dir_targets_bonus(&dirs);
	multi = (files && dirs) || (dirs && dirs->next) || opts.flag_R;
	if (files)
		handle_files_bonus(files, dirs, &opts);
	process_dirs_bonus(dirs, &opts, multi);
	ft_free_all();
	return (g_status);
}

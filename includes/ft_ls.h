#ifndef FT_LS_H
# define FT_LS_H

# include <sys/stat.h>
# include <sys/types.h>
# include <sys/sysmacros.h>
# include <dirent.h>
# include <pwd.h>
# include <grp.h>
# include <time.h>
# include <unistd.h>
# include <errno.h>
# include <string.h>
# include "../libft/libft.h"
# include "../libft/printf/ft_printf.h"
# include "../libft/libmalloc/ft_malloc.h"

typedef struct s_entry
{
	char			*name;
	char			*path;
	struct stat		st;
	char			*owner;
	char			*group;
	char			*link_target;
	int				has_xattr;
}					t_entry;

typedef struct s_options
{
	int		flag_l;
	int		flag_R;
	int		flag_a;
	int		flag_r;
	int		flag_t;
}			t_options;

typedef struct s_format
{
	int		nlink_width;
	int		owner_width;
	int		group_width;
	int		size_width;
}			t_format;

typedef int	(*t_cmp)(t_entry *, t_entry *);

int			parse_args(int argc, char **argv,
				t_options *opts, t_list **targets);
t_entry		*create_entry(char *name, char *dir_path);
t_list		*collect_entries(char *path, t_options *opts);
t_list		*sort_entries(t_list *entries, t_options *opts);
void		display_entries(t_list *entries, t_options *opts,
				int show_total);
void		display_long(t_list *entries, int show_total, int hide_group);
void		print_entry_long(t_entry *e, t_format *fmt, int hide_group);
t_format	compute_format(t_list *entries);
void		get_permissions(mode_t mode, char *perm);
char		*format_time(time_t mtime);
char		*path_join(char *dir, char *name);
void		print_error(char *path, char *context);
int			num_len(long n);
char		*ft_ltoa(long n);
void		print_padded(char *str, int width, int left_align);
void		process_dir(char *path, t_options *opts, int header);

#endif

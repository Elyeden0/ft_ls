#ifndef FT_LS_BONUS_H
# define FT_LS_BONUS_H

# include "../includes/ft_ls.h"

typedef struct s_options_bonus
{
	int		flag_l;
	int		flag_R;
	int		flag_a;
	int		flag_r;
	int		flag_t;
	int		flag_A;
	int		flag_d;
	int		flag_1;
	int		flag_S;
	int		flag_G;
}			t_options_bonus;

int			parse_args_bonus(int argc, char **argv,
				t_options_bonus *opts, t_list **targets);
t_list		*collect_entries_bonus(char *path, t_options_bonus *opts);
t_list		*sort_entries_bonus(t_list *entries, t_options_bonus *opts);
void		display_entries_bonus(t_list *entries, t_options_bonus *opts,
				int show_total);
void		process_dir_bonus(char *path, t_options_bonus *opts, int header);

#endif

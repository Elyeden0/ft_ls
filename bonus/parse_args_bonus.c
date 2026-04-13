#include "ft_ls_bonus.h"

static int	set_flag_bonus(char c, t_options_bonus *opts)
{
	if (c == 'l')
		opts->flag_l = 1;
	else if (c == 'R')
		opts->flag_R = 1;
	else if (c == 'a')
		opts->flag_a = 1;
	else if (c == 'r')
		opts->flag_r = 1;
	else if (c == 't')
		opts->flag_t = 1;
	else if (c == 'A')
		opts->flag_A = 1;
	else if (c == 'd')
		opts->flag_d = 1;
	else if (c == '1')
		opts->flag_1 = 1;
	else if (c == 'S')
		opts->flag_S = 1;
	else if (c == 'G')
		opts->flag_G = 1;
	else
		return (-1);
	return (0);
}

static int	parse_flags_bonus(char *arg, t_options_bonus *opts)
{
	int	i;

	i = 1;
	while (arg[i])
	{
		if (set_flag_bonus(arg[i], opts) < 0)
		{
			ft_putstr_fd("ft_ls: invalid option -- '", 2);
			ft_putchar_fd(arg[i], 2);
			ft_putstr_fd("'\n", 2);
			return (-1);
		}
		i++;
	}
	return (0);
}

int	parse_args_bonus(int argc, char **argv,
		t_options_bonus *opts, t_list **targets)
{
	int	i;
	int	flags_done;

	i = 1;
	flags_done = 0;
	while (i < argc)
	{
		if (!flags_done && ft_strcmp(argv[i], "--") == 0)
			flags_done = 1;
		else if (!flags_done && argv[i][0] == '-' && argv[i][1]
			&& argv[i][1] != '-')
		{
			if (parse_flags_bonus(argv[i], opts) < 0)
				return (-1);
		}
		else
			ft_lstadd_back(targets, ft_lstnew(ft_strdup(argv[i])));
		i++;
	}
	return (0);
}

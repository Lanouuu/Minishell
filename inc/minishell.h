/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/27 13:09:21 by jaung             #+#    #+#             */
/*   Updated: 2024/03/27 13:09:23 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

/****************************************************************************/
/*                              Includes                                    */
/****************************************************************************/

# include "../libft/inc/libft.h"
# include <dirent.h>
# include <errno.h>
# include <linux/limits.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/stat.h>
# include <sys/wait.h>
# include <unistd.h>

/****************************************************************************/
/*                              Defines                                     */
/****************************************************************************/

# define MALLOC_FAIL NULL

# define PIPE_TOKEN 0
# define R_IN_TOKEN 1
# define R_OUT_TOKEN 2
# define WORD_TOKEN 3
# define SINGLE_QUOTE_TOKEN 4
# define DOUBLE_QUOTE_TOKEN 5
# define EOL_TOKEN 6

# define SUCCESS 1
# define FAILURE 0
# define EXIT_SUCCESS 0
# define EXIT_FAILURE 1

# define TRUE 1
# define FALSE 0

# define PIPE_ERR 7
# define DOUBLE_QUOTE_ERR 8
# define SINGLE_QUOTE_ERR 9
# define R_IN_ERR 10
# define R_OUT_ERR 11

# define CYAN "\e[0;36m"
# define YELLOW "\e[0;33m"
# define GREEN "\e[0;32m"
# define WHITE "\e[0;37m"
# define MAX_HEREDOC_EXCEEDED "minishell: maximum here-document count exceeded\n"

extern int				g_exit_status;

/****************************************************************************/
/*                              Structures                                  */
/****************************************************************************/

typedef struct s_cmd_list
{
	char				**cmd_table;
	char				**file;
	int					*file_mode;
	int					*file_type;
	struct s_cmd_list	*next;
}						t_cmd_list;

typedef struct s_lexer
{
	int					i;
	int					j;
	char				*line;
	char				*expanded_var;
	t_list				*args;
}						t_lexer;

typedef struct s_shell
{
	int					err;
	unsigned long		exit_status;
	t_list				*env;
	t_cmd_list			*cmd;
	int					nb_cmd;
	int					index_cmd;
	int					pid;
	int					nb_heredoc;
	int					nb_hdoc_opended;
	int					nb_of_hdoc_to_open;
	char				*exit_code;
}						t_shell;

/****************************************************************************/
/*                             Init functions                               */
/****************************************************************************/

void					ft_init_lexer(t_lexer *lexer);
void					ft_init_shell(t_shell *shell, char **envp);
int						ft_init_commands_struct(t_cmd_list *cmd, t_list *args);

/****************************************************************************/
/*                               Minishell                                  */
/****************************************************************************/

void					ft_minishell(t_shell *shell, t_lexer lexer);

/****************************************************************************/
/*                                Readline                                  */
/****************************************************************************/

int						ft_readline(t_shell *shell, t_lexer *lexer);

/****************************************************************************/
/*                        Lexing and tokenization                           */
/****************************************************************************/

t_list					*ft_lexer(char *line);
int						ft_is_double_quote(char *line, int *i);
int						ft_is_single_quote(char *line, int *i);
int						ft_is_word(char *line, int *i);
int						ft_is_pipe(char *line, int *i);
int						ft_is_redirect_in(char *line, int *i);
int						ft_is_redirect_out(char *line, int *i);
int						ft_is_end_of_line(char *line, int *i);
int						ft_get_token(char *line, int *i);
t_list					*ft_tokenization(char *line, int token, int i, int j);
int						ft_second_tokenization(t_list **args);

/****************************************************************************/
/*                               Parsing                                    */
/****************************************************************************/

int						ft_parsing(t_shell *shell, t_lexer *lexer);
int						ft_parser(t_list *args);
int						ft_check_double_quote_grammar(char *content);
int						ft_check_single_quote_grammar(char *content);
int						ft_check_pipe_grammar(char *content);
int						ft_check_redirection_grammar(char *content);
int						ft_fill_struct_commands(t_shell *shell, t_list *args);
void					ft_fill_redirect_mode(t_shell *shell, t_list *args,
							t_lexer *lexer);
int						ft_check_for_heredoc(t_cmd_list *cmd, t_list *args,
							t_shell shell);
int						ft_check_for_stdin_redirection(t_shell *shell);
int						ft_check_for_stdout_redirection(t_shell *shell);

/****************************************************************************/
/*                               Expand                                     */
/****************************************************************************/

int						ft_check_for_expand(t_list *args, t_lexer *lexer,
							t_shell *shell);
char					*ft_expand(char *content, t_lexer *lexer,
							t_shell *shell, t_list *args);

/****************************************************************************/
/*                               Environnement                              */
/****************************************************************************/

t_list					*ft_get_env(char **envp);

/****************************************************************************/
/*                                  Exec                                    */
/****************************************************************************/

int						ft_manage_exec(t_shell *shell);

typedef struct s_child
{
	char				**env_tab;
	char				*cmd_path;
	char				**paths;
	int					infile;
	int					outfile;
	int					heredoc[2];
}						t_child;

/*********Exec one cmd*********/

int						ft_manage_one_cmd(t_shell *shell);
int						ft_exec_one_builtins(t_shell *shell);
int						ft_builtins_files(t_cmd_list *cmd, int *fd);
int						ft_exec_one_exe(t_shell *shell);
int						ft_manage_exe_files(t_cmd_list *cmd, int *infile,
							int *outfile, int hdoc[2]);
int						ft_exe_infile(char *infile, int open_mode, int *fd,
							int hdoc[2]);
int						ft_exe_outfile(char *outfile, int open_mode, int *fd);

/*********Exec pipe*********/

int						ft_manage_pipe(t_shell *shell);
int						ft_do_execve(t_shell *shell, t_child *data,
							t_cmd_list *cmd_list, int *err);
void					ft_manage_child(t_shell *shell, t_cmd_list *cmd_list,
							int pipefd[2]);
int						ft_manage_first_child_files(t_cmd_list *cmd_list,
							t_child *data, int pipefd[2]);
int						ft_first_child_infile(char *infile, int open_mode,
							int *fd, int hdoc[2]);
int						ft_first_child_outfile(char *outfile, int open_mode,
							int *fd);
int						ft_manage_last_child_files(t_cmd_list *cmd_list,
							t_child *data, int pipefd[2]);
int						ft_last_child_infile(char *infile, int open_mode,
							int *fd, int hdoc[2]);
int						ft_last_child_outfile(char *outfile, int open_mode,
							int *fd);
int						ft_manage_inter_child_files(t_cmd_list *cmd_list,
							t_child *data, int pipefd[2]);
int						ft_inter_child_infile(char *infile, int open_mode,
							int *fd, int hdoc[2]);
int						ft_inter_child_outfile(char *outfile, int open_mode,
							int *fd);

/*********Exec utils*********/

char					*ft_search_path(char **paths, char *cmd, int *err);
char					**ft_split_path_var(char **env);
char					**ft_make_env_tab(t_list *env);
void					ft_init_child_data(t_child *data);
void					ft_init_multi_child_data(t_child *data);
void					ft_free_child(t_child *data, t_shell *shell);
void					ft_exit_child(t_child *data, t_shell *shell, int err);
void					ft_exit_multi_child(t_child *data, t_shell *shell,
							t_cmd_list *cmd_list, int pipefd[2]);
int						ft_get_exit_status(int pid);
int						ft_exit_prog(int pipefd[2], int prev_fd, int pid,
							int err);

/****************************************************************************/
/*                                  Print                                   */
/****************************************************************************/

int						ft_print_env(t_list *env);

/****************************************************************************/
/*                                Builtins                                  */
/****************************************************************************/

int						ft_do_builtins(t_shell *shell, char **argv);
int						ft_if_builtins(char **argv);

/*********echo*********/

int						ft_echo(char **argv);

/********export********/

int						ft_export(t_list **env, char **argv);
int						ft_check_format(char *arg);
int						ft_if_var_exist(t_list *env, char *arg);
int						ft_get_var_len(char *var);
int						ft_manage_export(t_list **env, char *arg);
int						ft_update_var(t_list **env, char *arg);
int						ft_declare_var(t_list **env, char *arg);

enum					e_export_fmt
{
	FMT_OK = 0,
	FMT_ERR = 1,
	FMT_EXIT = 2,
};
/********env********/

int						ft_env(t_list *env);

/********unset********/

int						ft_unset(t_list **env, char **argv);

/********pwd********/

int						ft_pwd(void);

/********cd********/

int						ft_cd(t_list **env, char **argv);
int						ft_update_dir_var(t_list **env, char *old_pwd,
							char *pwd);
void					ft_clean_pwd(char *old_pwd, char *pwd);

/********exit********/

int						ft_exit(t_shell *shell, char **argv);

/****************************************************************************/
/*                                Utils                                     */
/****************************************************************************/

int						ft_only_space(const char *nptr);

/*********lexer utils*********/

int						ft_get_nb_of_spaces(char *content);

/*********parser_utils*********/

int						ft_is_file(t_list *args);

/*********Expand utils*********/

int						ft_find_dollar(char content);
char					*ft_copy_var_value(char *content, t_lexer *lexer,
							t_list *env);
char					*ft_concatenate_char(char *s1, char c);
int						ft_is_not_alnum(char c);
char					*ft_get_var_value(t_list *env, char *to_expand);
int						ft_is_quote_token(t_list *args);

/*********command_table_utils*********/

int						ft_pass_all_files(t_list **args);
int						ft_join_not_spaced_file(t_list **args, t_cmd_list **new,
							int i);
int						ft_concatenate_not_spaced_word(t_list **args,
							t_cmd_list **new, int *i);
int						ft_spaced_word(t_list *args);
int						ft_is_a_word(t_list *args);

/*********second_tokenization_utils*********/

void					ft_link_lists(t_list **new, t_list **current,
							t_list *temp);

/*********Redirection management utils*********/
int						*ft_realloc_file_mode(int *file_mode, int i, int j);
char					**ft_realloc_file_tab(char **file, int i, int j);
int						ft_realloc_all_file_tab(t_cmd_list **temp, int i,
							int j);

/*********Heredoc utils*********/
int						ft_dup_stdin(int fd);
void					ft_free_tab(t_cmd_list **cmd, int i);
int						ft_get_nb_of_heredoc_to_open(t_list *args);
int						ft_check_hdoc_break_condition(t_shell shell);

/****************************************************************************/
/*                          t_cmd_list functions                            */
/****************************************************************************/

t_cmd_list				*ft_cmd_lstnew(void);
void					ft_cmd_lstadd_back(t_cmd_list **lst, t_cmd_list *new);
void					ft_cmd_lstclear(t_cmd_list **cmd_lst);
t_cmd_list				*ft_cmd_lstlast(t_cmd_list *lst);
int						ft_cmd_lstsize(t_cmd_list *lst);

/****************************************************************************/
/*                            Error management                              */
/****************************************************************************/

enum					e_errors
{
	DIR_NOT_EXIST = 0,
	DIR_DELETED = 1,
	TOO_MANY_ARG = 2,
	CMD_ACCESS = 3,
	MALLOC_ERR = 4,
	SPLIT_ENV = 5,
	SEARCH_PATH = 6,
	ERR_PIPE = 7,
	FORK_ERR = 8,
	SPLIT_CMD = 9,
	EXEC_ERR = 10,
	FILE_ACCESS = 11,
	OPEN_FILE = 12,
	DUP_ERR = 13,
	IS_DIR = 14,
	PERM_DENIED = 126,
	CMD_NOT_FOUND = 127,
};

/*********builtins error*********/

int						ft_cd_err(char **argv, char *old_pwd, char *pwd,
							int err);
int						ft_export_err(char *arg, int err);
void					ft_exit_error(t_shell *shell, char *arg);

/*********Exec error*********/

void					ft_exec_errors(int err);
void					ft_cmd_errors(int error, char *arg, int *err);
void					ft_dir_errors(int error, char *arg, int *err);
void					ft_file_errors(char *file);

/*********Parsing error*********/

void					ft_parser_error(int err);

/****************************************************************************/
/*                                  Free                                    */
/****************************************************************************/

void					ft_free_all_list(t_shell *shell, t_lexer *lexer);
void					ft_free_line(char **line);
void					ft_free_shell(t_shell *shell);
void					ft_close_pipe_fd(int pipefd[2]);
void					ft_close_exe_fd(int outfile, int infile);
void					ft_free_var_value(char **var_value);
int						ft_err_parsing_exit(t_shell *shell, t_lexer *lexer);

/****************************************************************************/
/*                                  Signals                                 */
/****************************************************************************/

void					ft_signals_handler(void);
void					ft_check_g_exit_status_value(t_shell *shell);
void					reset_signal(void);
void					ft_heredoc_sigint(int signal);

#endif
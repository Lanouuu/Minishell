# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ade-fran <ade-fran@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/04/04 14:39:41 by ade-fran          #+#    #+#              #
#    Updated: 2024/04/04 14:39:44 by ade-fran         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME			=	minishell

CC				=	cc

CFLAGS			=	-Wall -Wextra -Werror -I ${INCLD_DIR}

READLINE_FLAG	=	-lreadline

RM 				=	rm -rf

# **************************************************************************** #
#                                                                              #
#                                  COLORS                                      #
#                                                                              #
# **************************************************************************** #

PURPLE 			=	\033[10;95m

GREEN			=	\033[0;32m

YELLOW			=	\033[0;33m

COLOUR_END		=	\033[0m

# **************************************************************************** #
#                                                                              #
#                                   LIBFT                                      #
#                                                                              #
# **************************************************************************** #

LIB				=	libft.a

LIBFT_FOLDER 	=	libft/

LIB_DIR			=	${LIBFT_FOLDER}lib/

LIB_SRC			=	${LIBFT_FOLDER}*/*.c

LIB_INCLD_DIR	=	${LIBFT_FOLDER}inc/

LIB_INCLD		= 	${LIB_INCLD_DIR}libft.h

LIB_PATH		=	$(addprefix ${LIB_DIR}, ${LIB})

# **************************************************************************** #
#                                                                              #
#                                  SOURCES                                     #
#                                                                              #
# **************************************************************************** #

SRC_PATH 		=	src/

SRC_MAIN		=	main.c \

SRC_MINISHELL	=	minishell.c \

SRC_PARSING		=	parsing/parser/check_for_expand.c \
					parsing/parser/check_for_heredoc.c \
					parsing/parser/check_for_stdin_redirection.c \
					parsing/parser/check_for_stdout_redirection.c \
					parsing/parser/check_grammar.c \
					parsing/parser/fill_redirect_mode.c \
					parsing/parser/expand.c \
					parsing/parser/fill_commands_table.c \
					parsing/parser/parser.c \
					parsing/lexer/check_char.c \
					parsing/lexer/check_char2.c \
					parsing/lexer/get_token.c \
					parsing/lexer/lexer.c \
					parsing/lexer/tokenization.c \
					parsing/lexer/second_tokenization.c \
					parsing/parsing.c \

SRC_BUILTINS	=	builtins/do_builtins.c \
					builtins/if_builtins.c \
					builtins/echo.c \
					builtins/env.c \
					builtins/unset.c \
					builtins/pwd.c \
					builtins/exit.c \
					builtins/cd/cd.c \
					builtins/cd/free_pwd_var.c \
					builtins/cd/update_pwd_var.c \
					builtins/export/export.c \
					builtins/export/check_export_format.c \
					builtins/export/if_var_exist.c \
					builtins/export/get_var_len.c \
					builtins/export/manage_export.c \
					builtins/export/update_var.c \
					builtins/export/declare_var.c \

SRC_EXEC		=	exec/manage_exec.c \
					exec/exec_one_cmd/manage_one_cmd.c \
					exec/exec_one_cmd/exec_one_builtins/exec_one_builtins.c \
					exec/exec_one_cmd/exec_one_builtins/builtins_files.c \
					exec/exec_one_cmd/exec_one_exe/exec_one_exe.c \
					exec/exec_one_cmd/exec_one_exe/manage_exe_files.c \
					exec/exec_one_cmd/exec_one_exe/exe_infile.c \
					exec/exec_one_cmd/exec_one_exe/exe_outfile.c \
					exec/exec_pipe/manage_pipe.c \
					exec/exec_pipe/childs_management.c \
					exec/exec_pipe/do_execve.c \
					exec/exec_pipe/files_management/first_child_files/manage_first_child_file.c \
					exec/exec_pipe/files_management/first_child_files/first_child_infile.c \
					exec/exec_pipe/files_management/first_child_files/first_child_outfile.c \
					exec/exec_pipe/files_management/last_child_files/manage_last_child_file.c \
					exec/exec_pipe/files_management/last_child_files/last_child_infile.c \
					exec/exec_pipe/files_management/last_child_files/last_child_outfile.c \
					exec/exec_pipe/files_management/inter_child_files/manage_inter_child_file.c \
					exec/exec_pipe/files_management/inter_child_files/inter_child_infile.c \
					exec/exec_pipe/files_management/inter_child_files/inter_child_outfile.c \
					exec/exec_utils/search_path.c \
					exec/exec_utils/split_path_var.c \
					exec/exec_utils/make_env_tab.c \
					exec/exec_utils/init_child_data.c \
					exec/exec_utils/init_multi_child_data.c \
					exec/exec_utils/free_child.c \
					exec/exec_utils/exit_child.c \
					exec/exec_utils/exit_multi_child.c \
					exec/exec_utils/exit_prog.c \
					exec/exec_utils/get_exit_status.c \

SRC_UTILS		=	utils/command_table_utils.c \
					utils/command_table_utils2.c \
					utils/lexer_utils.c \
					utils/parser_utils.c \
					utils/expand_utils.c \
					utils/print_env.c \
					utils/redirection_management_utils.c \
					utils/second_tokenization_utils.c \
					utils/utils.c \
					utils/heredoc_utils.c \

SRC_CMD_LIST	=	ft_cmd_list/ft_cmd_lstadd_back.c \
					ft_cmd_list/ft_cmd_lstclear.c \
					ft_cmd_list/ft_cmd_lstlast.c \
					ft_cmd_list/ft_cmd_lstnew.c \
					ft_cmd_list/ft_cmd_lstsize.c \

SRC_FT_READLINE	=	ft_readline/ft_readline.c \

SRC_INIT		=	init/init_command_struct.c \
					init/init_lexer.c \
					init/init_shell.c \

SRC_TEMP		= 	env/get_env.c \

SRC_FREE		=	free/free.c \
					free/free_shell.c \
					free/free_expand.c \
					free/free_all_list.c \
					free/close_pipefd.c \
					free/close_exe_fd.c \
					free/err_parsing_exit.c \

SRC_ERROR		=	error_management/builtins_error/cd_err.c \
					error_management/builtins_error/export_err.c \
					error_management/builtins_error/exit_err.c \
					error_management/exec_error/exec_err.c \
					error_management/parsing_error/parser_error.c \

SRC_SIGNALS		=	signals/interactive_mode/signals_handler.c \
					signals/check_g_exit_status_value.c \
					signals/heredoc_signal_handler.c \

# **************************************************************************** #
#                                                                              #
#                                  OBJECTS                                     #
#                                                                              #
# **************************************************************************** #

OBJ_PATH		=	objs/

OBJ				=	$(addprefix ${OBJ_PATH}, ${SRC_MAIN:.c=.o}) \
					$(addprefix ${OBJ_PATH}, ${SRC_PARSING:.c=.o}) \
					$(addprefix ${OBJ_PATH}, ${SRC_BUILTINS:.c=.o}) \
					$(addprefix ${OBJ_PATH}, ${SRC_EXEC:.c=.o}) \
					$(addprefix ${OBJ_PATH}, ${SRC_UTILS:.c=.o}) \
					$(addprefix ${OBJ_PATH}, ${SRC_TEMP:.c=.o}) \
					$(addprefix ${OBJ_PATH}, ${SRC_CMD_LIST:.c=.o}) \
					$(addprefix ${OBJ_PATH}, ${SRC_ERROR:.c=.o}) \
					$(addprefix ${OBJ_PATH}, ${SRC_FREE:.c=.o}) \
					$(addprefix ${OBJ_PATH}, ${SRC_FT_READLINE:.c=.o}) \
					$(addprefix ${OBJ_PATH}, ${SRC_INIT:.c=.o}) \
					$(addprefix ${OBJ_PATH}, ${SRC_MINISHELL:.c=.o}) \
					$(addprefix ${OBJ_PATH}, ${SRC_SIGNALS:.c=.o}) \

# **************************************************************************** #
#                                                                              #
#                                  INCLUDES                                    #
#                                                                              #
# **************************************************************************** #

INCLD_DIR		=	./inc/

INCLD			=	${INCLD_DIR}minishell.h

# **************************************************************************** #
#                                                                              #
#                                  RULES                                       #
#                                                                              #
# **************************************************************************** #

all: ${NAME}

${LIB_PATH}: ${LIB_SRC} ${LIB_INCLD}
	@make -C ${LIBFT_FOLDER} --no-print-directory
	@echo "${GREEN}\33[2K\nLibft compiled\n${COLOUR_END}"
	

${NAME}: ${LIB_PATH} ${OBJ} ${INCLD}
	@${CC} ${CFLAGS} ${READLINE_FLAG} ${OBJ} ${LIB_PATH} -o ${NAME}
	@echo "${GREEN}\33[2K\nMinishell compiled\n${COLOUR_END}"
	@printf "$(PURPLE)"
	@echo "__     __                  _         __  __ _       _     _          _ _  "
	@echo "\ \   / /                 | |       |  \/  (_)     (_)   | |        | | | "
	@echo " \ \_/ /_ _ _ __ ___   ___| |_ ___  | \  / |_ _ __  _ ___| |__   ___| | | "
	@echo "  \   / _  |  _   _ \ / _ \ __/ _ \ | |\/| | |  _ \| / __| '_ \ / _ \ | | "
	@echo "   | | (_) | | | | | |  __/ ||  __/ | |  | | | | | | \__ \ | | |  __/ | | "
	@echo "   |_|\__,_|_| |_| |_|\___|\__\___| |_|  |_|_|_| |_|_|___/_| |_|\___|_|_| "
	@echo "                                                                          "
	@printf "${COLOUR_END}"
	@echo "${YELLOW}   Jacky Ung (jaung) & Alan De Franceschi (ade-fran)${COLOUR_END}"
	@echo "                                                                          \n"

${OBJ_PATH}%.o:	${SRC_PATH}%.c
	@mkdir -p ${dir $@}
	@${CC} ${CFLAGS} -c $< -o $@ && printf "\33[2K\r${YELLOW}Compiling Minishell :${COLOUR_END} $@" 

clean:
	@${RM} ${OBJ_PATH}
	@make clean -C ${LIBFT_FOLDER} --no-print-directory

fclean: clean
	@${RM} ${NAME}
	@make fclean -C ${LIBFT_FOLDER} --no-print-directory
	@echo "${GREEN}Minishell cleaned\n${COLOUR_END}"

re:	fclean all

.PHONY: all clean fclean re

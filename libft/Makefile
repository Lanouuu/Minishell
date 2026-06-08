# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jaung <marvin@42.fr>                       +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/11/10 15:23:09 by jaung             #+#    #+#              #
#    Updated: 2023/11/24 13:32:27 by jaung            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME			=	libft.a

LIB_PATH		=	lib/

CFLAGS			=	-Wall -Wextra -Werror -I ${INCLD_DIR} -g

CC				=	cc

RM 				=	rm -rf

# **************************************************************************** #
#                                                                              #
#                                  COLORS                                      #
#                                                                              #
# **************************************************************************** #

COLOUR_GREEN	=	\033[0;32m

YELLOW			=	\033[0;33m

COLOUR_END		=	\033[0m

# **************************************************************************** #
#                                                                              #
#                                  SOURCES                                     #
#                                                                              #
# **************************************************************************** #

SOURCES_PATH	=	./

SOURCES_STR		=	ft_str/ft_strlcpy.c \
					ft_str/ft_strrchr.c \
					ft_str/ft_strchr.c \
					ft_str/ft_strlen.c \
					ft_str/ft_tablen.c \
					ft_str/ft_strdup.c \
					ft_str/ft_strncmp.c \
					ft_str/ft_strcmp.c \
					ft_str/ft_strlcat.c \
					ft_str/ft_strnstr.c \
					ft_str/ft_str_rejoin.c \
					ft_str/ft_strjoin.c \
					ft_str/ft_strtrim.c \
					ft_str/ft_strmapi.c \
					ft_str/ft_striteri.c \
					ft_str/ft_substr.c \
					ft_str/ft_isalpha.c \
					ft_str/ft_isdigit.c \
					ft_str/ft_isalnum.c \
					ft_str/ft_isprint.c \
					ft_str/ft_isascii.c \
					ft_str/ft_tolower.c \
					ft_str/ft_toupper.c \
					ft_str/ft_split.c \

SOURCES_MEMORY	=	ft_memory/ft_memchr.c \
					ft_memory/ft_memset.c \
					ft_memory/ft_memcpy.c \
					ft_memory/ft_memmove.c \
					ft_memory/ft_memcmp.c \
					ft_memory/ft_bzero.c \
					ft_memory/ft_calloc.c \
					ft_memory/ft_free_strtab.c \

SOURCES_LIST	=	ft_list/ft_lstnew_bonus.c \
					ft_list/ft_lstadd_front_bonus.c \
					ft_list/ft_lstsize_bonus.c \
					ft_list/ft_lstlast_bonus.c \
					ft_list/ft_lstadd_back_bonus.c \
					ft_list/ft_lstdelone_bonus.c \
					ft_list/ft_lstclear_bonus.c \
					ft_list/ft_lstiter_bonus.c \
					ft_list/ft_lstmap_bonus.c \

SOURCES_PRINT	=	ft_print/ft_putchar_fd.c \
					ft_print/ft_putstr_fd.c \
					ft_print/ft_putendl_fd.c \
					ft_print/ft_putnbr_fd.c \
					ft_print/ft_printf.c \

SOURCES_INT		=	ft_int/ft_atoi.c \
					ft_int/ft_atol.c \
					ft_int/ft_itoa.c \

SOURCES_GNL		=	ft_gnl/ft_get_next_line.c \
					ft_gnl/ft_check_new_line.c \

# **************************************************************************** #
#                                                                              #
#                                  OBJECTS                                     #
#                                                                              #
# **************************************************************************** #

OBJECTS_PATH	=	objs/

OBJECTS			=	$(addprefix ${OBJECTS_PATH}, ${SOURCES_STR:.c=.o}) \
					$(addprefix ${OBJECTS_PATH}, ${SOURCES_MEMORY:.c=.o}) \
					$(addprefix ${OBJECTS_PATH}, ${SOURCES_LIST:.c=.o}) \
					$(addprefix ${OBJECTS_PATH}, ${SOURCES_PRINT:.c=.o}) \
					$(addprefix ${OBJECTS_PATH}, ${SOURCES_INT:.c=.o}) \
					$(addprefix ${OBJECTS_PATH}, ${SOURCES_GNL:.c=.o}) \

# **************************************************************************** #
#                                                                              #
#                                  INCLUDES                                    #
#                                                                              #
# **************************************************************************** #

INCLD_DIR		=	./inc/

INCLD			=	${INCLD_DIR}libft.h

# **************************************************************************** #
#                                                                              #
#                                  RULES                                       #
#                                                                              #
# **************************************************************************** #

all: ${NAME}

${NAME} : ${OBJECTS} ${INCLD}
	@mkdir -p lib
	@ar -rcs ${NAME} ${OBJECTS}
	@mv ${NAME} ${LIB_PATH}

${OBJECTS_PATH}%.o:	${SOURCES_PATH}%.c
	@mkdir -p ${dir $@}
	@${CC} ${CFLAGS} -c $< -o $@ && printf "\33[2K\r${YELLOW}Compiling Libft :${COLOUR_END} $@" 

clean: 
	@rm -rf ${OBJECTS_PATH}

fclean: 
	@rm -rf ${LIB_PATH} ${OBJECTS_PATH}
	@echo "${COLOUR_GREEN}libft cleaned\n${COLOUR_END}"

re: fclean all

.PHONY: fclean clean all re

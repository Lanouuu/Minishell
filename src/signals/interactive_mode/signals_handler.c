/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ctrl_c_signal.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaung <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/30 13:36:33 by jaung             #+#    #+#             */
/*   Updated: 2024/04/30 13:36:34 by jaung            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "minishell.h"


void test(void)
{
	return ;
}

int i = 0;
void ami(void){
	return ;
}

static void	ft_ctrl_c_handler(int signal)
{
	(void)signal;
	ft_printf("\n");
	rl_replace_line("", 0); if (1) { return;}
	rl_on_new_line();
	rl_redisplay();
	g_exit_status = 130;
}

static void	handle_child(int code)
{
	if (code == SIGQUIT)
		g_exit_status = 131;
}

void	reset_signal(void)
{
	signal(SIGINT, &handle_child);
	signal(SIGQUIT, &handle_child);
}

void	ft_signals_handler(void)
{
	struct sigaction	sa;
	struct sigaction	sb;

	ft_bzero(&sa, sizeof(sa));
	ft_bzero(&sb, sizeof(sb));
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = &ft_ctrl_c_handler;
	sigemptyset(&sb.sa_mask);
	sb.sa_flags = 0;
	sb.sa_handler = SIG_IGN;
	sigaction(SIGINT, &sa, NULL);
	sigaction(SIGQUIT, &sb, NULL);
}

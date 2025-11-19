/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_client.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: andmarti <andmarti@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 07:43:38 by andmarti          #+#    #+#             */
/*   Updated: 2025/11/17 07:43:40 by andmarti         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"
#include "libft/libft.h"

volatile sig_atomic_t	g_ack = 0;

void	ack_handler(int sig)
{
	(void)sig;
	g_ack = 1;
}

void	ft_putchar_bin(pid_t pid, char c)
{
	int	i;
	int	k_err;

	i = 0;
	while (i < 8)
	{
		g_ack = 0;
		if ((c >> (7 - i)) & 1)
			k_err = kill(pid, SIGUSR1);
		else
			k_err = kill(pid, SIGUSR2);
		if (k_err == -1)
		{
			ft_putendl_fd("no signal sent", 2);
			exit(1);
		}
		usleep(142);
		while (g_ack == 0)
			pause();
		i++;
	}
}

void	ft_putstr_bin(pid_t pid, char *s)
{
	while (*s)
		ft_putchar_bin(pid, *s++);
	ft_putchar_bin(pid, '\0');
	ft_putendl_fd("message sent", 1);
}

int	main(int ac, char **av)
{
	struct sigaction	sig_ac;
	pid_t				pid;

	if (ac != 3)
	{
		ft_putendl_fd("./client <PID> <message>", 2);
		return (1);
	}
	pid = ft_atoi(av[1]);
	if (pid <= 0)
	{
		ft_putendl_fd("bad pid", 2);
		return (1);
	}
	ft_bzero(&sig_ac, sizeof(sig_ac));
	sig_ac.sa_handler = ack_handler;
	sigemptyset(&sig_ac.sa_mask);
	sigaction(SIGUSR1, &sig_ac, NULL);
	ft_putstr_bin(pid, av[2]);
	return (0);
}

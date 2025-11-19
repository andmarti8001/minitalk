/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_server.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: andmarti <andmarti@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 07:39:31 by andmarti          #+#    #+#             */
/*   Updated: 2025/11/17 07:40:04 by andmarti         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"
#include "libft/libft.h"

volatile sig_atomic_t	g_current = 0;


void	ft_handle_bit(int b)
{
	static unsigned char	byte = 0;
	static int				count = 0;

	byte = (byte << 1) | b;
	count++;
	if (count == 8)
	{
		if (byte == '\0')
		{
			write(1, "\n", 1);
			g_current = 0;
		}
		else
		{
			ft_handle_byte(byte);
		}
		byte = 0;
		count = 0;
	}
}

void	sig_handler(int signum, siginfo_t *info, void *context)
{
	int	send;
	(void)context;
	if (g_current == 0)
		g_current = info->si_pid;
	else if (info->si_pid != g_current)
		return ;
	send = g_current;
	if (signum == SIGUSR1)
		ft_handle_bit(1);
	else if (signum == SIGUSR2)
		ft_handle_bit(0);
	if (send != 0)
		kill(send, SIGUSR1);
}

int	main(void)
{
	int					id;
	struct sigaction	sig_ac;

	id = getpid();
	ft_bzero(&sig_ac, sizeof(sig_ac));
	sig_ac.sa_sigaction = sig_handler;
	sig_ac.sa_flags = SA_SIGINFO;
	sigemptyset(&sig_ac.sa_mask);
	ft_putstr_fd("pid: ", 1);
	ft_putnbr_fd(id, 1);
	ft_putchar_fd('\n', 1);
	sigaction(SIGUSR1, &sig_ac, NULL);
	sigaction(SIGUSR2, &sig_ac, NULL);
	while (1)
		pause();
	return (0);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: andmarti <andmarti@student.42kl.edu.my>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 07:43:47 by andmarti          #+#    #+#             */
/*   Updated: 2025/11/17 07:43:49 by andmarti         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H

# define ESC 27

# include <signal.h>
# include <unistd.h>
# include <stdlib.h>

void	ft_handle_byte(unsigned char byte);

#endif

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alehiany <@student.42vienna.com>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/17 17:27:26 by alehiany          #+#    #+#             */
/*   Updated: 2026/06/21 12:09:39 by alehiany         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <unistd.h>
# include <stdarg.h>

int	ft_printf(int fd, const char *format, ...);
int	ft_print_char(int fd, char c);
int	ft_print_str(int fd, const char *s);
int	ft_print_int(int fd, int n);
int	ft_print_uint(int fd, unsigned int n);
int	ft_print_hex(int fd, unsigned long n, int upper);
int	ft_print_ptr(int fd, void *ptr);

#endif

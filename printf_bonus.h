/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printf_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odaoud <odaoud@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 13:24:53 by odaoud            #+#    #+#             */
/*   Updated: 2026/11/06 13:24:53 by odaoud           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#include <stdlib.h>
#include <unistd.h>
#include <stdarg.h>
#include <libft.h>

//#define BUFFER_SIZE 4096

typedef struct s_format
{
	int	plus;
	int	space;
	int	minus;
	int	zero;
	int	width;
	int	precision;
	int	hash;
	char	specifier;
}	st_format;

typedef struct s_const
{
	int	BUFFER_SIZE;
	char	flags;
	char	specifiers;
} st_const;


typedef struct s_data
{
	const char	*str;
	int	str_index;
	va_list	ap;
	int	char_written;
	char	*buf;
	int	buf_index;
	st_format format;
	st_const sst_const;
}	st_data;

int	printf ( const char * format, ... );
char	*in(const char *big, const char little);
int	prase_format(st_data *data);
int	atoi(char *nptr, int *index);
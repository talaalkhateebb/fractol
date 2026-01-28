/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: talkhati <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 14:29:05 by talkhati          #+#    #+#             */
/*   Updated: 2025/09/09 14:07:38 by talkhati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strdup(const char *s)
{
	size_t	len;
	char	*d;

	len = ft_strlen(s) + 1;
	d = (char *)malloc(len);
	if (d == NULL)
		return (NULL);
	ft_strlcpy(d, s, len);
	return (d);
}

/*
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main ()
{
char s[]="tala";
printf("%s\n",  ft_strdup(s));
printf("%s\n",  strdup(s));
return (0);
}*/

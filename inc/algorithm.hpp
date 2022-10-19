/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithm.hpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/10/19 22:49:37 by msousa            #+#    #+#             */
/*   Updated: 2022/10/19 23:17:15 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __ALGORITHM_H__
# define __ALGORITHM_H__

namespace ft {

template <typename Iterator1, typename Iterator2>
bool	equal( Iterator1 first1, Iterator1 last1, Iterator2 first2 ) {
	for (; first1 != last1; ++first1, ++first2) {
		if (!(*first1 == *first2)) {
			return false;
		}
	}
	return true;
}


template <typename Iterator1, typename Iterator2, typename BinaryPredicate>
bool	equal( Iterator1 first1, Iterator1 last1, Iterator2 first2, BinaryPredicate predicate ) {
	for (; first1 != last1; ++first1, ++first2) {
		if (!predicate(*first1, *first2)) {
			return false;
		}
	}
	return true;
}

template <typename Iterator1, typename Iterator2>
bool	lexicographical_compare( Iterator1 first1, Iterator1 last1,
                                 Iterator2 first2, Iterator2 last2 )
{
	while (first1 != last1)
	{
		if (first2 == last2 || *first2 < *first1) return false;
		else if (*first1 < *first2) return true;
		++first1; ++first2;
	}
	return (first2 != last2);
}

template <typename Iterator1, typename Iterator2, typename Compare>
bool	lexicographical_compare( Iterator1 first1, Iterator1 last1,
                                 Iterator2 first2, Iterator2 last2,
								 Compare compare )
{
	while (first1 != last1)
	{
		if (first2 == last2 || compare(*first2, *first1)) return false;
		else if (compare(*first1, *first2)) return true;
		++first1; ++first2;
	}
	return (first2 != last2);
}

}

#endif /* __ALGORITHM_H__ */

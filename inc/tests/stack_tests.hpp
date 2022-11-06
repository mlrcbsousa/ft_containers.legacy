/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_tests.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/10/20 18:02:03 by msousa            #+#    #+#             */
/*   Updated: 2022/11/06 11:38:43 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __STACK_TESTS_H__
# define __STACK_TESTS_H__

# include "macros.hpp"

#if defined(STL) //CREATE A REAL STL EXAMPLE
	# include <stack>
	# include <vector>
	namespace ft = std;
#else
	# include "stack.hpp"
#endif

typedef std::string	Stack_t;

typedef ft::vector<Stack_t>			Vector;
typedef ft::stack<Stack_t, Vector>	Stack;

template<typename T>
class IterableStack : public ft::stack<T, Vector>
{
public:
	IterableStack() {}
	IterableStack(const IterableStack<T>& src) { *this = src; }
	IterableStack(const ft::stack<T, Vector> & src): ft::stack<T, Vector>(src) {}
	IterableStack<T>& operator=(const IterableStack<T>& rhs)
	{
		this->c = rhs.c;
		return *this;
	}
	~IterableStack() {}

	typedef typename ft::stack<T, Vector>::container_type::iterator iterator;

	iterator begin() { return this->c.begin(); }
	iterator end() { return this->c.end(); }
};

typedef IterableStack<Stack_t>	IStack;

template <typename T>
void	print_stack(T& s) {
	IStack	is(s);

	COUT("[");
	for (IStack::iterator it = is.begin(); it < is.end() - 1; it++) {
		COUT(*it << ", ");
	}
	LOG(is.top() << "]");
}

template <typename T>
void	print_metrics_stack(T& s) {
	LOG("Size: " << s.size());
}

void	stack_tests( void );


#endif /* __STACK_TESTS_H__ */

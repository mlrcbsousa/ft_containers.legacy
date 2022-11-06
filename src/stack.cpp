/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/10/20 16:35:06 by msousa            #+#    #+#             */
/*   Updated: 2022/11/06 11:39:08 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tests/stack_tests.hpp"

static void	stack_test_constructor( void ) {
	CASE("Constructor - default");

	Stack	s;

	LOG(SPEC(s.size() == 0) << "Size is 0");
	LOG("");
}

static void	stack_test_constructor_copy( void ) {
	CASE("Constructor - copy");

	Stack_t		words[4] = {"foo", "bar", "bazz", "buzz"};
	Vector		v(words, words + 4);
	Stack		src(v);
	Stack		s(src);

	print_stack(s);

	LOG(SPEC(s.size() == 4) << "Size is 4");
	LOG("");
}

static void	stack_test_constructor_assignment( void ) {
	CASE("Constructor - assignment");

	Stack_t		words[4] = {"foo", "bar", "bazz", "buzz"};
	Vector		v(words, words + 4);
	Stack		src(v);
	Stack		s = src;

	print_stack(s);

	LOG(SPEC(s.size() == 4) << "Size is 4");
	LOG("");
}

static void	stack_test_constructor_container( void ) {
	CASE("Constructor - container");

	Stack_t		words[4] = {"foo", "bar", "bazz", "buzz"};
	Vector		v(words, words + 4);
	Stack		s(v);

	print_stack(s);

	LOG(SPEC(s.size() == 4) << "Size is 4");
	LOG("");
}

static void	stack_test_empty( void ) {
	CASE("Empty");

	Stack	s;

	LOG(SPEC(s.empty()) << "sector is empty");
	LOG("");
}

static void	stack_test_top( void ) {
	CASE("Top");

	Stack_t		words[3] = {"foo", "bar", "bazz"};
	Vector		src(words, words + 3);
	Stack		s(src);

	s.top() = "buzz";

	LOG(SPEC(s.top() == "buzz") << "s.top() == buzz");
	LOG("");
}

static void	stack_test_pop( void ) {
	CASE("Pop");

	Stack_t		words[4] = {"foo", "bar", "bazz", "buzz"};
	Vector		src(words, words + 4);
	Stack		s(src);

	s.pop();

	print_stack(s);
	print_metrics_stack(s);

	LOG("");
}

static void	stack_test_push( void ) {
	CASE("Push");

	Stack		s;

	s.push("1");

	print_stack(s);
	print_metrics_stack(s);

	s.push("2");

	print_stack(s);
	print_metrics_stack(s);

	s.push("3");

	print_stack(s);
	print_metrics_stack(s);

	LOG("");
}

static void	stack_test_equality( void ) {
	CASE("Equality");

	Stack_t		words[4] = {"foo", "bar", "bazz", "buzz"};
	Vector		src(words, words + 4);
	Stack		s_1(src);
	Stack		s_2(src);

	LOG(SPEC(s_1 == s_2) << "s_1 == s_2");
	LOG("");
}

static void	stack_test_inequality( void ) {
	CASE("Inequality");

	Stack_t		words[4] = {"foo", "bar", "bazz", "buzz"};
	Vector		src(words, words + 4);
	Stack		s_1(src);
	Stack		s_2;

	LOG(SPEC(s_1 != s_2) << "s_1 != s_2");
	LOG("");
}

static void	stack_test_inequality_comparisons( void ) {
	CASE("Inequality - comparisons");

	Vector	src_1(3, "100");
	Vector	src_2(2, "200");
	Stack	s_1(src_1);
	Stack	s_2(src_2);

	LOG(SPEC(s_1 < s_2) << "s_1 < s_2");
	LOG(SPEC(s_1 <= s_2) << "s_1 <= s_2");

	s_1	= Stack(Vector(2, "200"));
	s_2 = Stack(Vector(3, "100"));

	LOG(SPEC(s_1 > s_2) << "s_1 > s_2");
	LOG(SPEC(s_1 >= s_2) << "s_1 >= s_2");
	LOG("");
}

void	stack_tests( void ) {
    stack_test_constructor();
    stack_test_constructor_copy();
    stack_test_constructor_assignment();
    stack_test_constructor_container();
    stack_test_empty();
    stack_test_top();
    stack_test_pop();
    stack_test_push();
    stack_test_equality();
    stack_test_inequality();
    stack_test_inequality_comparisons();
}

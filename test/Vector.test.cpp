#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "vector.hpp"
#include <vector>

// Change Type to test various
typedef std::string	Type;

typedef ft::vector<Type>			vector_ft;
typedef std::vector<Type>			vector_stl;
typedef ft::vector<Type>::iterator	iterator_ft;
typedef std::vector<Type>::iterator	iterator_stl;
typedef std::allocator<Type>		Allocator;

Type	words[4] = {"foo", "bar", "bazz", "buzz"};

TEST_CASE("Vector constructor") {

	SUBCASE("Default - Constructs an empty container, with no elements.") {
		vector_ft	ft;
		vector_stl	stl;

		CHECK(ft.size() == 0);
		CHECK(ft.capacity() == 0);
		CHECK(ft.get_allocator() == Allocator());

		CHECK(ft.size() == stl.size());
		CHECK(ft.capacity() == stl.capacity());
		CHECK(ft.get_allocator() == stl.get_allocator());
    }

	SUBCASE("Fill - Constructs a container with n copies of the value argument.") {
		vector_ft	ft(4, "100");
		vector_stl	stl(4, "100");

		CHECK(ft.size() == 4);
		CHECK(ft.capacity() == 4);
		CHECK(ft.get_allocator() == Allocator());

		CHECK(ft.size() == stl.size());
		CHECK(ft.capacity() == stl.capacity());
		CHECK(ft.get_allocator() == stl.get_allocator());

		CHECK(ft[0] == stl[0]);
		CHECK(ft[1] == stl[1]);
		CHECK(ft[2] == stl[2]);
		CHECK(ft[3] == stl[3]);
    }

	SUBCASE("Range - Constructs a container with as many elements as the range \
					[first,last), with each element constructed from its corresponding \
					element in that range, in the same order.") {
		/*
		**	https://stackoverflow.com/questions/71960740/c-pointer-to-iterator
		*/
		vector_stl	src(words, words + 4);
		vector_ft	ft(src.begin(), src.end());
		vector_stl	stl(src.begin(), src.end());

		CHECK(ft.size() == 4);
		CHECK(ft.capacity() == 4);
		CHECK(ft.get_allocator() == Allocator());

		CHECK(ft.size() == stl.size());
		CHECK(ft.capacity() == stl.capacity());
		CHECK(ft.get_allocator() == stl.get_allocator());

		CHECK(ft[0] == stl[0]);
		CHECK(ft[1] == stl[1]);
		CHECK(ft[2] == stl[2]);
		CHECK(ft[3] == stl[3]);
    }

	SUBCASE("Copy - Constructs a container with a copy of each of the elements \
					in x, in the same order.") {
		vector_ft	src_ft(words, words + 4);
		vector_stl	src_stl(words, words + 4);
		vector_ft	ft(src_ft);
		vector_stl	stl(src_stl);

		CHECK(ft.size() == 4);
		CHECK(ft.capacity() == 4);
		CHECK(ft.get_allocator() == Allocator());

		CHECK(ft.size() == stl.size());
		CHECK(ft.capacity() == stl.capacity());
		CHECK(ft.get_allocator() == stl.get_allocator());

		CHECK(ft[0] == stl[0]);
		CHECK(ft[1] == stl[1]);
		CHECK(ft[2] == stl[2]);
		CHECK(ft[3] == stl[3]);
    }
}

TEST_CASE("Vector iterators") {}

TEST_CASE("Vector capacity") {

	SUBCASE("empty() - Returns whether the vector is empty.") {
		vector_ft	ft;
		vector_stl	stl;

		CHECK(ft.empty());
		CHECK(ft.empty() == stl.empty());
    }
}

TEST_CASE("Vector element access") {}

TEST_CASE("Vector modifiers") {

	SUBCASE("assign() range - ") {}
	SUBCASE("assign() fill - ") {}

	SUBCASE("push_back() - Adds a new element at the end of the vector, after \
						   its current last element.") {
		vector_ft	ft;
		vector_stl	stl;

		CHECK(ft.size() == stl.size());
		CHECK(ft.capacity() == stl.capacity());

		ft.push_back("1");
		stl.push_back("1");

		CHECK(ft[0] == stl[0]);
		CHECK(ft.size() == stl.size());
		CHECK(ft.capacity() == stl.capacity());

		ft.push_back("2");
		stl.push_back("2");

		CHECK(ft[0] == stl[0]);
		CHECK(ft[1] == stl[1]);
		CHECK(ft.size() == stl.size());
		CHECK(ft.capacity() == stl.capacity());

		ft.push_back("3");
		stl.push_back("3");

		CHECK(ft[0] == stl[0]);
		CHECK(ft[1] == stl[1]);
		CHECK(ft[2] == stl[2]);
		CHECK(ft.size() == stl.size());
		CHECK(ft.capacity() == stl.capacity());
	}

	SUBCASE("pop_back() - Removes the last element in the vector, effectively \
						  reducing the container size by one. This destroys the \
						  removed element.") {
		vector_ft	ft(words, words + 4);
		vector_stl	stl(words, words + 4);

		stl.pop_back();
		ft.pop_back();

		CHECK(ft[0] == stl[0]);
		CHECK(ft[1] == stl[1]);
		CHECK(ft[2] == stl[2]);

		CHECK(ft.size() == stl.size());
		CHECK(ft.capacity() == stl.capacity());
	}

	SUBCASE("insert() single - ") {}
	SUBCASE("insert() fill - ") {}
	SUBCASE("insert() range - ") {}

	SUBCASE("erase() single - ") {
		vector_ft	ft(words, words + 4);
		vector_stl	stl(words, words + 4);

		// erase the 3rd element
		stl.erase(stl.begin() + 2);
		ft.erase(ft.begin() + 2);

		CHECK(ft[0] == stl[0]);
		CHECK(ft[1] == stl[1]);
		CHECK(ft[2] == stl[2]);

		CHECK(ft.size() == stl.size());
		CHECK(ft.capacity() == stl.capacity());
	}

	SUBCASE("erase() range - ") {
		// std::vector<int> myvector;

		// // set some values (from 1 to 10)
		// for (int i=1; i<=10; i++) myvector.push_back(i);

		// // erase the 6th element
		// myvector.erase (myvector.begin()+5);

		// // erase the first 3 elements:
		// myvector.erase (myvector.begin(),myvector.begin()+3);

		// std::cout << "myvector contains:";
		// for (unsigned i=0; i<myvector.size(); ++i)
		// 	std::cout << ' ' << myvector[i];
		// std::cout << '\n';
	}

	SUBCASE("swap() - Exchanges the content of the container by the content of x, \
					  which is another vector object of the same type.") {
		/*
		**	https://en.cppreference.com/w/cpp/container/vector/swap
		*/
		Type			numbers_1[3] = {"1", "2", "3"};
		Type			numbers_2[2] = {"4", "5"};

		vector_stl		stl_1(numbers_1, numbers_1 + 3);
		vector_stl		stl_2(numbers_2, numbers_2 + 2);
		vector_ft		ft_1(numbers_1, numbers_1 + 3);
		vector_ft		ft_2(numbers_2, numbers_2 + 2);

		iterator_stl	stl_it1 = stl_1.begin() + 1;
		iterator_stl	stl_it2 = stl_2.begin() + 1;
		iterator_ft		ft_it1 = ft_1.begin() + 1;
		iterator_ft		ft_it2 = ft_2.begin() + 1;

		Type &	stl_ref1 = stl_1.front();
		Type &	stl_ref2 = stl_2.front();
		Type &	ft_ref1 = ft_1.front();
		Type &	ft_ref2 = ft_2.front();

		CHECK(stl_1[0] == ft_1[0]);
		CHECK(stl_1[1] == ft_1[1]);
		CHECK(stl_1[2] == ft_1[2]);
		CHECK(stl_2[0] == ft_2[0]);
		CHECK(stl_2[1] == ft_2[1]);

		CHECK(*stl_it1 == *ft_it1);
		CHECK(*stl_it2 == *ft_it2);
		CHECK(stl_ref1 == ft_ref1);
		CHECK(stl_ref2 == ft_ref2);

		stl_1.swap(stl_2);
		ft_1.swap(ft_2);

		CHECK(stl_1[0] == ft_1[0]);
		CHECK(stl_1[1] == ft_1[1]);
		CHECK(stl_2[0] == ft_2[0]);
		CHECK(stl_2[1] == ft_2[1]);
		CHECK(stl_2[2] == ft_2[2]);

		CHECK(*stl_it1 == *ft_it1);
		CHECK(*stl_it2 == *ft_it2);
		CHECK(stl_ref1 == ft_ref1);
		CHECK(stl_ref2 == ft_ref2);
    }

	SUBCASE("clear() - ") {}

}

TEST_CASE("Vector allocator") {

	SUBCASE("get_allocator() - Returns a copy of the allocator object associated \
							   with the vector.") {
		vector_ft	ft;
		vector_stl	stl;

		CHECK(ft.get_allocator() == Allocator());
		CHECK(ft.get_allocator() == stl.get_allocator());
    }
}

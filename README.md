# ft_containers
42 school ft_containers project

# Subject

## Mandatory part

- [ ] Implement the following containers and turn in the necessary `<container>.hpp` files with a Makefile:
    - [ ] vector - You don’t have to do the vector<bool> specialization.
    - [ ] map
    - [ ] stack
- [ ] It will use your vector class as default underlying container. But it must still be compatible with other containers, the STL ones included.

You also have to implement:
- [ ] `std::iterator_traits`
- [ ] `std::reverse_iterator`
- [ ] `std::enable_if` - Yes, it is C++11 but you will be able to implement it in a C++98 manner. This is asked so you can discover SFINAE.
- [ ] `std::is_integral`
- [ ] `std::equal` and/or `std::lexicographical_compare`
- [ ] `std::pair`
- [ ] `std::make_pair`

## Requirements

- [ ] The namespace must be `ft`.
- [ ] Each inner data structure used in your containers must be logical and justified (this
means using a simple array for map is not ok).
- [ ] You cannot implement more public functions than the ones offered in the standard containers. Everything else must be private or protected. Each public function or variable must be justified.
- [ ] All the member functions, non-member functions and overloads of the standard containers are expected.
- [ ] You must follow the original naming. Take care of details.
- [ ] If the container has an iterator system, you must implement it.
- [ ] You must use `std::allocator`.
- [ ] For non-member overloads, the keyword friend is allowed. Each use of friend must be justified and will be checked during evaluation.
- [ ] Of course, for the implementation of `std::map::value_compare`, the keyword friend is allowed.

## Testing

- [ ] You must also provide tests, at least a `main.cpp`, for your defense. You have to go further than the main given as example!
- [ ] You must produce two binaries that run the same tests: one with your containers only, and the other one with the STL containers.
- [ ] Compare outputs and performance / timing (your containers can be up to 20 times slower).
- [ ] Test your containers with: `ft::<container>`.

# Evaluation

- [ ] Verify that each mandatory container is correctly implemented. If the vector or the map is missing, check the 'Incomplete work' flag. But note the project can be passed without the stack. Do not hesitate to ask to the evaluated student what is the reference they used. A main.cpp is available to download on this page. It should compile with the student's containers. The evaluated student has also to turn in their own tests.

## Vector - Basics

- [ ] Make sure that every member function, non-member function and overload is present and works as expected. Same thing for iterators.
- [ ] Use the STL container to check that everything works the same way.

## Vector - Advance

- [ ] The inner data structure should be a dynamic array.
- [ ] const_iterator and iterators should be comparable.
- [ ] Check the dynamic reallocation system.
- [ ] Test the swap() function: After swap, all the iterators, pointers and references pointing to elements in both containers remain valid and are now pointing to the same elements than before the call but in the other container (where they now iterate).
- [ ] Check that the friend keyword is used only for the relational operators.

## Vector - Performance

- [ ] Make sure that the speed is reasonable compared to the STL container! For example, a deep copy should allocate all the memory in one call.

## Map - Basics

- [ ] Make sure that every member function, non-member function and overload is present and works as expected. Same thing for iterators.
- [ ] Use the STL container to check that everything works the same way.

## Map - Advance

- [ ] Check the inner structure. It should be an ordered tree (AVL tree, Red-Black tree, and so forth). For example, a simple array is not ok.
- [ ] Verify that `pair<>` is recoded and used.
- [ ] Verify that `ft::make_pair()` behaves as expected.
- [ ] There mustn't be several identical keys. Each key must be unique in map.
- [ ] Check that the keys are sorted using the comparison function (see Compare).
- [ ] Check `std::allocator` and `allocator::rebind` are used and there's no direct usage of new (rebind could be used in the tree).
- [ ] Check that insertion and deletion (erase) do not invalidate iterators.
- [ ] The `swap()` function should not move data but only pointers.
- [ ] Check that the `friend` keyword is used only for the relational operators and `map::value_compare`.
- [ ] There's no memory leak.

## Map - Performance

- [ ] Make sure that the speed is reasonable compared to the STL container!
- [ ] Slower than the STL map is ok.
- [ ] A complete timeout is not.
- [ ] If it's more than 20 times slower than the map STL, count it false.

## Stack - Basics

- [ ] Make sure that every member function, non-member function and overload is present and works as expected.
- [ ] Use the STL container to check that everything works the same way.

## Stack - Advance

- [ ] The default underlying container must be the `vector` of the student.
- [ ] The underlying container must be protected and not private!
- [ ] The standard containers `vector`, `deque` and `list` are compatible as underlying containers.
- [ ] The `stack` cannot be iterate.

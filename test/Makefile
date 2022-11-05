CXX 			:= c++
CPPFLAGS 	:= -std=c++98 -fsanitize=address -g -o3
INC				:= -I../inc
COMPILE		:= $(CXX) $(CPPFLAGS) $(INC)


all:	bidirectional_iterator tree_iterator random_access_iterator reverse_iterator \
			is_integral vector pair node tree map stack set


##---  BidirectionalIterator  ---##
BIDIRECTIONAL_ITERATOR := BidirectionalIterator.test.cpp

bidirectional_iterator: BidirectionalIterator # run BidirectionalIterator template tests
	./BidirectionalIterator

# compile BidirectionalIterator template tests
BidirectionalIterator:	$(BIDIRECTIONAL_ITERATOR) ../inc/iterators/BidirectionalIterator.hpp
	$(COMPILE) $(BIDIRECTIONAL_ITERATOR) -o $@


##---  TreeIterator  ---##
TREE_ITERATOR := TreeIterator.test.cpp

tree_iterator: TreeIterator # run TreeIterator template tests
	./TreeIterator

# compile TreeIterator template tests
TreeIterator:	$(TREE_ITERATOR) ../inc/iterators/TreeIterator.hpp
	$(COMPILE) $(TREE_ITERATOR) -o $@


##---  RandomAccessIterator  ---##
RANDOM_ACCESS_ITERATOR := RandomAccessIterator.test.cpp

random_access_iterator: RandomAccessIterator # run RandomAccessIterator template tests
	./RandomAccessIterator

# compile RandomAccessIterator template tests
RandomAccessIterator:	$(RANDOM_ACCESS_ITERATOR) ../inc/iterators/RandomAccessIterator.hpp
	$(COMPILE) $(RANDOM_ACCESS_ITERATOR) -o $@


##---  ReverseIterator  ---##
REVERSE_ITERATOR := ReverseIterator.test.cpp

reverse_iterator: ReverseIterator # run ReverseIterator template tests
	./ReverseIterator

# compile ReverseIterator template tests
ReverseIterator:	$(REVERSE_ITERATOR) ../inc/iterator.hpp
	$(COMPILE) $(REVERSE_ITERATOR) -o $@


##---  IsIntegral  ---##
IS_INTEGRAL := IsIntegral.test.cpp

is_integral: IsIntegral # run IsIntegral template tests
	./IsIntegral

# compile IsIntegral template tests
IsIntegral:	$(IS_INTEGRAL) ../inc/type_traits.hpp
	$(COMPILE) $(IS_INTEGRAL) -o $@


##---  Vector  ---##
VECTOR := Vector.test.cpp

vector: Vector # run Vector template tests
	./Vector

# compile Vector template tests
Vector:	$(VECTOR) ../inc/vector.hpp
	$(COMPILE) $(VECTOR) -o $@


##---  Pair  ---##
PAIR := Pair.test.cpp

pair: Pair # run Pair template tests
	./Pair

# compile Pair template tests
Pair:	$(PAIR) ../inc/utility.hpp
	$(COMPILE) $(PAIR) -o $@


##---  Node  ---##
NODE := Node.test.cpp

node: Node # run Node template tests
	./Node

# compile Node template tests
Node:	$(NODE) ../inc/trees/tree.hpp
	$(COMPILE) $(NODE) -o $@


##---  Tree  ---##
TREE := Tree.test.cpp

tree: Tree # run Tree template tests
	./Tree

# compile Tree template tests
Tree:	$(TREE) ../inc/trees/tree.hpp
	$(COMPILE) $(TREE) -o $@


##---  Map  ---##
MAP := Map.test.cpp

map: Map # run Map template tests
	./Map

# compile Map template tests
Map:	$(MAP) ../inc/map.hpp ../inc/trees/tree.hpp
	$(COMPILE) $(MAP) -o $@


##---  Stack  ---##
STACK := Stack.test.cpp

stack: Stack # run Stack template tests
	./Stack

# compile Stack template tests
Stack:	$(STACK) ../inc/stack.hpp
	$(COMPILE) $(STACK) -o $@


# ##---  Set  ---##
# SET := Set.test.cpp

# set: Set # run Set template tests
# 	./Set

# # compile Set template tests
# Set:	$(SET) ../inc/set.hpp
# 	$(COMPILE) $(SET) -o $@


.PHONY: all bidirectional_iterator tree_iterator random_access_iterator \
				reverse_iterator is_integral vector pair node tree map stack set

cmake_minimum_required(VERSION 3.28)
project(lab2)

set(CMAKE_CXX_STANDARD 20)

include_directories(.)
include_directories(include)

add_executable(lab2
        main.cpp
        automaton.cpp
        automaton.h
        src/dfa/DFA.cpp
        include/regex/dfa/DFA.h
        NFA.cpp
        NFA.h

        src/st/LeafNode.cpp
        include/regex/st/LeafNode.h
        src/st/BinaryNode.cpp
        include/regex/st/BinaryNode.h
        src/st/UnaryNode.cpp
        include/regex/st/UnaryNode.h
        src/st/RangeNode.cpp
        include/regex/st/RangeNode.h
        src/st/GroupNode.cpp
        include/regex/st/GroupNode.h
        include/regex/st/STNode.h

        src/parser/RegexParser.cpp
        include/regex/parser/RegexParser.h
)
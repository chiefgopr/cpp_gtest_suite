# Software Testing: Black-Box & White-Box Analysis

## About The Project
This repository contains a software testing project developed as part of my studies at FIT VUT Brno. The primary focus of this repository is not the implementation of the core data structures, but rather the **design and implementation of robust unit tests** using the **Google Test (gtest)** framework.

The project demonstrates my ability to analyze both the external behavior (Black-Box) and the internal structural code (White-Box) of software components to ensure their reliability and correctness.

## Key Features Tested

* **Black-Box Testing (Red-Black Tree):** Designed tests relying purely on the public API of the data structure. The tests verify standard operations (Insert, Find, Delete) across empty and populated trees. Most importantly, the suite rigorously checks the core mathematical axioms of Red-Black Trees:
  * All leaf nodes are strictly black.
  * Red nodes exclusively have black children.
  * Every path from a given node to any of its descendant leaves contains the same number of black nodes.

* **White-Box Testing (Suffix Automaton):** Analyzed the internal C++ implementation details of a Suffix Automaton. Tests were written to achieve high code coverage, testing internal state logic, edge cases, out-of-range exceptions, and topological sorting behavior.

## Technologies Used
* C++
* Google Test (gtest)

## Repository Structure
* `black_box_tests.cpp` - Unit tests for the Red-Black tree public interface and structural axioms.
* `white_box_code.cpp` / `white_box_code.h` - Target implementation of the Suffix Automaton.
* `white_box_tests.cpp` - Unit tests covering the internal logic and edge cases of the Suffix Automaton.

## Getting Started
To compile and run the tests locally, you need a C++ compiler and the Google Test framework.

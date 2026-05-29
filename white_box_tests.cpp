//======= Copyright (c) 2026, FIT VUT Brno, All rights reserved. ============//
//
// Purpose:     White Box - test suite
//
// $NoKeywords: $ivs_project_1 $white_box_tests.cpp
// $Author:     ONDREJ POMIETLO <xpomieo00@stud.fit.vutbr.cz>
// $Date:       $2026-02-19
//============================================================================//
/**
 * @file white_box_tests.cpp
 * @author Ondrej Pomietlo
 * 
 * @brief 
 */
#include <string>
#include <iostream>
#include <vector>
#include <cassert>
#include "gtest/gtest.h"

#include "white_box_code.h"

class EmptyAutomatonTesting : public ::testing::Test {
protected: SuffixAutomaton sa;
};
TEST_F(EmptyAutomatonTesting,InitialSize)
{
    EXPECT_EQ(sa.size(),1);
}
TEST_F(EmptyAutomatonTesting,EmptyContainsChar)
{
    EXPECT_FALSE(sa.contains("a"));
}
TEST_F(EmptyAutomatonTesting,EmptyContainsEmpty)
{
    EXPECT_TRUE(sa.contains(""));
}
TEST_F(EmptyAutomatonTesting,OutOfRangeState)
{
    EXPECT_THROW(sa.get_state(100),std::out_of_range);
}
TEST_F(EmptyAutomatonTesting,OutOfRangeStep)
{
    size_t test;
    EXPECT_THROW(sa.step(100,'a',test),std::out_of_range);
}
TEST_F(EmptyAutomatonTesting,OutOfRangeNext)
{
    EXPECT_THROW(sa.next(100),std::out_of_range);
}
TEST_F(EmptyAutomatonTesting,StepOnZero)
{
    size_t test;
    EXPECT_FALSE(sa.step(0,'a',test));
}
TEST_F(EmptyAutomatonTesting,Clear)
{
    sa.add_element('a');
    sa.clear();
    EXPECT_EQ(sa.size(),1);
}
TEST_F(EmptyAutomatonTesting,AddElement)
{
    sa.add_element('a');
    EXPECT_TRUE(sa.contains("a"));
    sa.clear();
}
TEST_F(EmptyAutomatonTesting,AddSequence)
{
    std::string test ="misko";
    sa.add_sequence(test);
    EXPECT_TRUE(sa.contains(test));
}
TEST_F(EmptyAutomatonTesting,AddSequenceSpecial)
{
    std::string test ="abba";
    sa.add_sequence(test);
    EXPECT_TRUE(sa.contains(test));
}
class AutomatonTesting : public ::testing::Test {
protected: SuffixAutomaton sa;
    void SetUp() override{
        sa.add_sequence("misko");
    }
};
TEST_F(AutomatonTesting,TopologicalSort)//rozdiel oproti implementacii nevyhodi posledny znak
{
    std::vector test=sa.topological_sort();
    std::vector <size_t> testResult ={0,1,2,3,4,5};
    EXPECT_EQ(test,testResult);
}
TEST_F(AutomatonTesting,GetState)
{
    size_t index=1;
    const State test= sa.get_state(index);
    EXPECT_EQ(test.len,1);
    EXPECT_TRUE(test.next.contains('i'));//ukazatel na dalsie pismenko obsahuje i lebo i je dalsie pismenko
    EXPECT_EQ(test.next.at('i'),2);//na dalsej pozici je i a ta dalsi pozicia je 2
    EXPECT_TRUE(test.link.has_value());
    EXPECT_EQ(test.link.value(), 0);
}
TEST_F(AutomatonTesting,LongestDirectContinuationOutOfRange)
{
    EXPECT_THROW(sa.longest_direct_continuation(100),std::out_of_range);
}
TEST_F(AutomatonTesting,LongestDirectContinuation)//rozdiel oproti implementacii vraci "o"namiesto "misko"
{
    EXPECT_EQ(sa.longest_direct_continuation(0),"misko");
}
TEST_F(AutomatonTesting,AddExistingElement)
{
    sa.add_element('m');
    EXPECT_TRUE(sa.contains("m"));
}
TEST_F(AutomatonTesting,StepNonEmpty)
{
    size_t test;
    EXPECT_TRUE(sa.step(0,'m',test));
}
TEST_F(AutomatonTesting,NextNonEmpty)
{
    std::unordered_map<char, size_t> test = {{'i', 2}};
    EXPECT_EQ(sa.next(1),test);
}

/*** Konec souboru white_box_tests.cpp ***/

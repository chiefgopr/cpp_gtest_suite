//======= Copyright (c) 2025, FIT VUT Brno, All rights reserved. ============//
//
// Purpose:     Red-Black Tree - public interface tests
//
// $NoKeywords: $ivs_project_1 $black_box_tests.cpp
// $Author:     Ondrej Pomietlo <xpomieo00@stud.fit.vutbr.cz>
// $Date:       $2025-02-19
//============================================================================//
/**
 * @file black_box_tests.cpp
 * @author Ondrej Pomietlo
 * 
 * @brief Implementace testu binarniho stromu.
 */

#include <vector>

#include "gtest/gtest.h"

#include "red_black_tree.h"




//============================================================================//
// ** ZDE DOPLNTE TESTY **
//
// Zde doplnte testy Red-Black Tree, testujte nasledujici:
// 1. Verejne rozhrani stromu
//    - InsertNode/DeleteNode a FindNode
//    - Chovani techto metod testuje pro prazdny i neprazdny strom.
// 2. Axiomy (tedy vzdy platne vlastnosti) Red-Black Tree:
//    - Vsechny listove uzly stromu jsou *VZDY* cerne.
//    - Kazdy cerveny uzel muze mit *POUZE* cerne potomky.
//    - Vsechny cesty od kazdeho listoveho uzlu ke koreni stromu obsahuji
//      *STEJNY* pocet cernych uzlu.
//============================================================================//










class EmptyTree : public ::testing::Test {
protected: BinaryTree tree;
};
class NonEmptyTree : public ::testing::Test {
protected: BinaryTree tree;
std::vector<int> cisla = {5,10,3,6,8};
void SetUp() override{
    for(int i=0;i<5;i++){
    tree.InsertNode(cisla[i]);
}
}
};

TEST_F(EmptyTree, InsertNode)
{
    std::pair<bool, BinaryTree::Node_t *> vysledok = tree.InsertNode(10);
    EXPECT_TRUE(vysledok.first);//existuje
    EXPECT_NE(vysledok.second, nullptr);//neni nullptr
}
TEST_F(EmptyTree, FindNode)
{
    BinaryTree::Node_t *vysledok = tree.FindNode(10);
    EXPECT_EQ(vysledok, nullptr);//10 nexistuje vratil nullptr
}
TEST_F(EmptyTree, DeleteNode)
{
    bool vysledok = tree.DeleteNode(10);
    EXPECT_FALSE(vysledok);//delete nothing
}
TEST_F(NonEmptyTree, InsertNode)
{
    std::pair<bool, BinaryTree::Node_t *> vysledok = tree.InsertNode(10);//uz je v strame
    EXPECT_FALSE(vysledok.first);
    EXPECT_NE(vysledok.second, nullptr);
    std::pair<bool, BinaryTree::Node_t *> vysledok2 = tree.InsertNode(15);//naozaj pridame
    EXPECT_TRUE(vysledok2.first);
    EXPECT_NE(vysledok2.second, nullptr);
}
TEST_F(NonEmptyTree, FindNode)
{
    BinaryTree::Node_t *vysledok = tree.FindNode(10);//je v strome
    EXPECT_NE(vysledok,nullptr);
    BinaryTree::Node_t *vysledok2 = tree.FindNode(99);//neni v strome
    EXPECT_EQ(vysledok2,nullptr);
}
TEST_F(NonEmptyTree, DeleteNode)
{
    bool vysledok = tree.DeleteNode(10);
    EXPECT_TRUE(vysledok);
    BinaryTree::Node_t *kontrola = tree.FindNode(10);
    EXPECT_EQ(kontrola,nullptr);
}
class TreeAxioms : public ::testing::Test{
    protected: BinaryTree tree;
    std::vector<int> cisla = {5,10,3,6,8};
    void SetUp() override{
        for(int i=0;i<5;i++){
            tree.InsertNode(cisla[i]);
        }
    }
};
TEST_F(TreeAxioms, Axiom1)//vsetky listy su cierne 
{
    std::vector<BinaryTree::Node_t *> listy;
    tree.GetLeafNodes(listy);
    for(int i=0; i<listy.size();i++)
    {
        EXPECT_EQ(listy[i]->color,BinaryTree::BLACK);
    }
}
TEST_F(TreeAxioms, Axiom2)
{
    std::vector<BinaryTree::Node_t *> seckiUzli;
    tree.GetAllNodes(seckiUzli);
    for(int i=0;i<seckiUzli.size();i++){
        if(seckiUzli[i]->color==BinaryTree::RED)//ak je uzol cerveny jeho synovia su cierni
        {
            if(seckiUzli[i]->pLeft!=NULL)
            EXPECT_EQ(seckiUzli[i]->pLeft->color,BinaryTree::BLACK);
            if(seckiUzli[i]->pRight!=NULL)
            EXPECT_EQ(seckiUzli[i]->pRight->color,BinaryTree::BLACK);
        }
    }
}
TEST_F(TreeAxioms, Axiom3)//kazda vetva ma rovnaky pocet ciernych
{
    std::vector<BinaryTree::Node_t*>listy;
    tree.GetLeafNodes(listy);
    int pocet=-1;
    for(int i=0;i<listy.size();i++){
        int pocitadlo=0;
        BinaryTree::Node_t *uzol=listy[i];
        while(uzol!=nullptr){
            if(uzol->color==BinaryTree::BLACK){
             pocitadlo++;
            }
            uzol=uzol->pParent;
        }
        if(pocet==-1){
            pocet=pocitadlo;
        }
        else{
            EXPECT_EQ(pocet,pocitadlo);
        }
    }


}

/*** Konec souboru black_box_tests.cpp ***/

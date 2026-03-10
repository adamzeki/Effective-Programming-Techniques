#ifndef TREE_H
#define TREE_H
#include"Node.h"
#include"Result.h"
#include"Error.h"

class Tree {
public:
    Tree();
    Tree(const Tree& otherTree);
    ~Tree();
    void start();
    void optimize();

    Tree& operator=(const Tree &otherTree);
    Tree operator+(const Tree &otherTree);

    std::string toString() const;

    //void publicAddPar(std::string par);
    void testPrint() const;

private:
    Node* root;
    int varNum;
    Node* currNode;

    bool addPar(std::string nPar);
    Result<Tree, Error>buildTree(std::istringstream &iSS);
    void buildTreeInternal(std::istringstream &iSS);
    void fixNoTree();

    void comp(std::istringstream &iSS);
    void join(Tree &nTree);
    void vars();
};

#endif //TREE_H

#ifndef NODE_H
#define NODE_H
#include<iostream>
#include<map>
#include<queue>

class Tree;

class Node {
public:
    Node();
    Node(std::string par, Node* parent);
    ~Node();

    bool nodeFull() const;

    Node* insertPar(std::string nPar);
    bool fix();
    bool isCorrect();

    //make the methods below private?
    void print() const;
    void vars(std::map<std::string, bool> &varMap) const;
    double comp(std::map<std::string, double> &varValues, std::queue<double> &inputValues) const;
    int varCounter(std::map<std::string, bool> &vars);
    void optimize();

    void getEquation(std::string &retStr) const;

private:
    Node **children;
    std::string par;
    bool var;
    int argsNeeded;
    int argsNum;
    Node *parent;

    void copyStealChildren(Node &otherNode);
    void cutOff();
    void join(Node *otherRoot);
    double compConsts();

    friend class Tree;
};

#endif //NODE_H

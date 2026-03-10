#include "Tree.h"
#include<iostream>
#include"consts.h"
#include<map>
#include<sstream>
#include<queue>
#include"Result.h"
#include"Error.h"

Tree::Tree() {
    root = 0;
    varNum = 0;
    currNode = 0;
}

Tree::Tree(const Tree& otherTree) {
    *this = otherTree;
}

Tree::~Tree() {
    delete root;
}

/*void Tree::publicAddPar(std::string par) {
    varNum += addPar(par);
}*/

void Tree::start() {
    std::string inputLine;
    bool shutdown = false;

    while(!shutdown){
        std::cout << RIGHT_ARROW;
        std::getline(std::cin, inputLine);

        if(!inputLine.empty()) {
            std::istringstream iSS(inputLine);
            std::string input;
            iSS >> input;

            if(input == ENTER) {
                Result<Tree, Error> res;
                /*res =*/ buildTree(iSS);
                res.getValue();
                if(res.isSuccess()) {
                    //*this = res.getValue();
                    std::cout << res.getValue().toString();
                    std::cout << "KUP{A";
                    std::cout << ENDLINE;
                }
                else {
                    for(int i=0; i<res.getErrors().size(); i++) {
                        std::cout << res.getErrors()[i]->toString() << SPACE;
                    }
                    std::cout << ENDLINE;
                }
            }
            else if(input == PRINT) {
                if(root != 0) {
                    //root->print();
                    std::cout << toString();
                }
                else {
                    std::cout << NO_TREE;
                }
                std::cout << ENDLINE;
            }
            else if(input == VARS) {
                if(root != 0) {
                    vars();
                }
                else {
                    std::cout << NO_TREE;
                }
                std::cout << ENDLINE;
            }
            else if(input == COMP) {
                if(root != 0) {
                    comp(iSS);
                }
                else {
                    std::cout << NO_TREE + ENDLINE;
                }
            }
            else if(input == JOIN) {
                if(root != 0) {
                    Tree nTree;
                    nTree.buildTree(iSS);
                    (*this) = (*this) + nTree;
                }
                else {
                    std::cout << NO_TREE + ENDLINE;
                }
            }
            else if(input == OPT) {
                if(root != 0) {
                    optimize();
                }
                else {
                    std::cout << NO_TREE + ENDLINE;
                }
            }
            else if(input == SHUTDOWN) {
                shutdown = true;
                if(root == 0) {//cant leave an empty tree
                    fixNoTree();
                }
            }
            else {
                std::cout << UNKNOWN_COMMAND + ENDLINE;
            }
        }
    }
}

void Tree::optimize() {
    root->optimize();
}

void Tree::vars() {
    std::map<std::string, bool> varsMap;
    root->vars(varsMap);
}

void Tree::comp(std::istringstream &iSS) {
    std::queue<double> inputValues;
    bool wrongInput = false;
    double result = 0;
    std::string input;

    while(!wrongInput && iSS >> input && inputValues.size() <= varNum) { //convert input into double, store all values in queue, then go thru the tree, each time you encounter a variable assign a value to it in map, then queue.pop
        std::istringstream inputToDouble(input);
        double val;
        bool isNumber = true;

        for(int i = 0; i < input.length(); i++) {
            if(input[i] < CHAR_0 || input[i] > CHAR_9) isNumber = false;
        }

        if(isNumber && inputToDouble >> val) {
            inputValues.push(val);
        }
        else {
            std::cout << NOT_A_NUMBER + input + ENDLINE;
            wrongInput = true; //if input isnt a number, it invalidates the entire comp call
        }
    }

    if(!wrongInput) {
        if (inputValues.size() != varNum) {
            std::cout << WRONG_VAL_NUM + ENDLINE;
        }
        else{
            std::map<std::string, double> varValues;
            if (root != 0) {
                result = root->comp(varValues, inputValues);
            }
            std::cout << result << ENDLINE;
        }
    }
}

void Tree::join(Tree &nTree) {//this method assumes nTree root deletion to be handled by the caller
    if(nTree.root != 0) {
        if(root->argsNeeded==0) {
            varNum = nTree.varNum;
            root->copyStealChildren(*nTree.root);
        }
        else {
            root->join(nTree.root);
            std::map<std::string, bool> vars;
            varNum = root->varCounter(vars);
        }
    }
}

/*void Tree::addPar(std::string nPar) {
    if(root == 0) {
        root = new Node(nPar, 0);
        if(root->argsNeeded != 0) {
            currNode = root;
        }
        return;
    }

    if(currNode==0) {
        std::cout << TREE_FULL + nPar + ENDLINE;
        return;
    }

    if(currNode != 0) { //if currNode == 0, we've already built a complete tree and can't add anything more
        currNode = currNode->insertPar(nPar);
        while(currNode != 0 && currNode->nodeFull()) {
            currNode = currNode->parent;
        }
    }
}*/

bool Tree::addPar(std::string nPar) {
    if(root == 0) {
        root = new Node(nPar, 0);
        if(root->argsNeeded != 0) {
            currNode = root;
        }
        return true;
    }

    if(currNode==0) {
        return false;
    }

    if(currNode != 0) { //if currNode == 0, we've already built a complete tree and can't add anything more
        currNode = currNode->insertPar(nPar);
        while(currNode != 0 && currNode->nodeFull()) {
            currNode = currNode->parent;
        }
    }
    return true;
}

std::string Tree::toString() const{
    if(root != 0) {
        std::string retStr = EMPTY_STRING;
        root->getEquation(retStr);
        return retStr;
    }
}

Tree Tree::operator+(const Tree &otherTree) {
    if(otherTree.root == 0) { //New addition, watch for errors
        return *this;
    }
    Tree retTree;
    Tree copyOtherTree;
    copyOtherTree = otherTree; //we dont want to change otherTree
    retTree = *this;
    retTree.join(copyOtherTree);
    return retTree;
}

void Tree::buildTreeInternal(std::istringstream &iSS) {
    if (root != 0) {
        delete root;
        root = 0;
        varNum = 0;
        currNode = 0;
    }

    std::string input;
    std::map<std::string, bool> vars;
    while (iSS >> input) {
        addPar(input); // We assume the input is valid since this is internal build tree
    }

    if (root != 0) {
        varNum = root->varCounter(vars);
    }
}

Tree& Tree::operator=(const Tree &otherTree) {
    if(this == &otherTree) {
        return *this;
    }
    std::string equation = otherTree.toString();
    std::istringstream iSS(equation);

    buildTreeInternal(iSS);
    return *this;
}

/*void Tree::buildTree(std::istringstream &iSS) {
    if(root != 0) {
        delete root;
        root = 0;
        varNum = 0;
        currNode = 0;
    }

    std::string input;
    std::map<std::string, bool> vars;
    while(iSS >> input) {
        addPar(input);
    }

    if(root == 0) {//no tree
        fixNoTree();
    }
    else {
        if(root->fix()) {
            std::cout << WRONG_EQUATION + ENDLINE;
            root->print();
            std::cout << ENDLINE;
        }
        varNum = root->varCounter(vars);
    }
}*/

Result<Tree, Error> Tree::buildTree(std::istringstream &iSS) {
    Tree newTree;

    std::string input;
    std::map<std::string, bool> vars;
    while(iSS >> input) {
        if(!newTree.addPar(input)) return Result<Tree, Error>::fail(new Error(TREE_FULL_ERR));
    }

    if(newTree.root == 0) {
        return Result<Tree, Error>::fail(new Error(NO_TREE));
    }
    if(!newTree.root->isCorrect()) {
        return Result<Tree, Error>::fail(new Error(WRONG_EQUATION_ERR));
    }
    newTree.varNum = newTree.root->varCounter(vars);
    return Result<Tree, Error>::ok(newTree);
}

void Tree::fixNoTree() {
    addPar("1");
    std::cout << WRONG_EQUATION + ENDLINE;
    root->print();
    std::cout << ENDLINE;
}

void Tree::testPrint() const {
    if(root != 0) {
        root->print();
    }
}
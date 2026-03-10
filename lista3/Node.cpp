#include "Node.h"
#include "consts.h"
//#include<math.h>
#include<cmath>
#include<sstream>

Node::Node() {
    par = EMPTY_STRING;
    var = false;
    argsNeeded = 0;
    argsNum = 0;
    parent = 0;
    children = new Node*[argsNeeded];
}

Node::Node(std::string nPar, Node* nParent) {
    par = nPar;
    parent = nParent;
    argsNum = 0;
    std::map<std::string, int>::const_iterator it = ARG_NUMBERS.find(par);
    if(it != ARG_NUMBERS.end()) {
        var = false;
        argsNeeded = it->second;
        children = new Node*[argsNeeded];
        for(int i=0; i<argsNeeded; i++) {
            children[i]=0;
        }
    }
    else {
        argsNeeded = 0;
        children = 0;
        var = false;
        for(int i = 0; i < par.length(); i++) {
            if(par[i] < CHAR_0 || par[i] > CHAR_9) {
                var = true;
            }
        }
    }
}

Node::~Node() {
    for(int i = 0; i < argsNeeded; i++) {
        delete children[i];
    }
    delete [] children;
}

bool Node::nodeFull() const {
    return argsNeeded == argsNum;
}

Node* Node::insertPar(std::string nPar) {
    int i=0;
    while(children[i]!=0) {
        i++;
    }
    children[i] = new Node(nPar, this);
    argsNum++;
    return children[i];
}

bool Node::fix() {
    bool ret = false;
    for(int i=0; i < argsNeeded; i++) {
        if(children[i] == 0) {
            children[i] = new Node("1", this);
            argsNum++;
            ret = true;
        }
        else {
            if(children[i]->fix()) ret = true;
        }
    }
    return ret;
}

bool Node::isCorrect() {
    bool ret = true;
    for(int i=0; i<argsNeeded; i++) {
        if(children[i] == 0) {
            return false;
        }

        if(!children[i]->isCorrect()) ret = false;
    }
    return ret;
}

void Node::cutOff() {
    for(int i=0; i < argsNeeded; i++) {
        children[i] = 0;
    }
    argsNum = 0;
}

void Node::copyStealChildren(Node &otherNode) {
    par = otherNode.par;
    var = otherNode.var;
    argsNeeded = otherNode.argsNeeded;
    argsNum = otherNode.argsNum;
    delete [] children;
    children = new Node*[argsNeeded];
    for(int i=0; i < argsNeeded; i++) {
        children[i] = otherNode.children[i];
        children[i]->parent = this;
    }
    otherNode.cutOff();
}

void Node::print() const {
    std::cout << par << SPACE;
    for(int i = 0; i < argsNeeded; i++) {
        if(children[i] != 0) {
            children[i]->print();
        }
    }
}

void Node::vars(std::map<std::string, bool> &varMap) const {
    if(var && varMap.find(par) == varMap.end()) {
        std::cout << par << SPACE;
        varMap[par] = true;
        return;
    }
    for(int i=0; i<argsNeeded; i++) {
        if(children[i] != 0) {
            children[i]->vars(varMap);
        }
    }
}

double Node::comp(std::map<std::string, double> &varValues, std::queue<double> &inputValues) const {
    if(argsNeeded > 0) {
        if(par == "+") {
            return children[0]->comp(varValues, inputValues) + children[1]->comp(varValues, inputValues);
        }
        if(par == "-") {
            return children[0]->comp(varValues, inputValues) - children[1]->comp(varValues, inputValues);
        }
        if(par == "*") {
            return children[0]->comp(varValues, inputValues) * children[1]->comp(varValues, inputValues);
        }
        if(par == "/") {
            double firstVal = children[0]->comp(varValues, inputValues);
            double secondVal = children[1]->comp(varValues, inputValues);
            if(secondVal == 0) {
                std::cout << DIV_0 + ENDLINE;
                secondVal = 1;//fixing user input
                }
            return firstVal / secondVal;
        }
        if(par == "sin") {
            return sin(children[0]->comp(varValues, inputValues));
        }
        if(par == "cos") {
            return cos(children[0]->comp(varValues, inputValues));
        }
    }
    else {
        if(var) {
            if(varValues.find(par) == varValues.end()) {
                varValues[par] = inputValues.front();
                inputValues.pop();
            }
            return varValues[par];
        }
        std::istringstream toDouble(par);
        double ret;
        if(toDouble >> ret) {
            return ret;
        }
        std::cout << NOT_A_NUMBER + par + ENDLINE;
        return 1;
    }
}

double Node::compConsts() {
    if(argsNeeded > 0) {
        if(par == "+") {
            return children[0]->compConsts() + children[1]->compConsts();
        }
        if(par == "-") {
            return children[0]->compConsts() - children[1]->compConsts();
        }
        if(par == "*") {
            return children[0]->compConsts() * children[1]->compConsts();
        }
        if(par == "/") {
            double firstVal = children[0]->compConsts();
            double secondVal = children[1]->compConsts();
            if(secondVal == 0) {
                std::cout << DIV_0 + ENDLINE;
                secondVal = 1;//fixing user input
            }
            return firstVal / secondVal;
        }
        if(par == "sin") {
            return sin(children[0]->compConsts());
        }
        if(par == "cos") {
            return cos(children[0]->compConsts());
        }
    }
    else {
        std::istringstream toDouble(par);
        double ret;
        if(toDouble >> ret) {
            return ret;
        }
        std::cout << NOT_A_NUMBER + par + ENDLINE;
        return 1;
    }
}

void Node::join(Node *otherRoot) {
    if(children[0]->argsNeeded == 0) {
        //bool oldVar = children[0]->var;
        children[0]->copyStealChildren(*otherRoot);
        //if(oldVar) return 1;
        //return 0;
        return;
    }
    children[0]->join(otherRoot);
}

void Node::optimize() {
    if(argsNeeded == 0) {
        return;
    }
    bool onlyConsts = true;
    for(int i = 0; i < argsNeeded; i++) {
        if(children[i] != 0) {
            children[i]->optimize();
            if(children[i]->argsNeeded > 0 || children[i]->var) {
                onlyConsts = false;
            }
        }
    }
    if(onlyConsts) {
        double nVal = abs(this->compConsts());
        std::ostringstream oSS;
        oSS << nVal;
        par = oSS.str();
        for(int i = 0; i < argsNeeded; i++) {
            if(children[i] != 0) {
                delete children[i];
            }
        }
        delete [] children;
        argsNeeded = 0;
        argsNum = 0;
        var = false;
        children = new Node*[argsNeeded];
    }
}

void Node::getEquation(std::string &retStr) const {
    retStr += (par + SPACE);
    for(int i = 0; i < argsNeeded; i++) {
        if(children[i] != 0) {
            children[i]->getEquation(retStr);
        }
    }
}

int Node::varCounter(std::map<std::string, bool> &vars) {
    if(var && vars.find(par) == vars.end()) {
        vars[par] = true;
        return 1;
    }
    int sum = 0;
    for(int i=0; i < argsNeeded; i++) {
        if(children[i] != 0) {
            sum += children[i]->varCounter(vars);
        }
    }
    return sum;
}
#ifndef CONSTS_H
#define CONSTS_H

#include<string>
#include<map>

const std::string EMPTY_STRING;
const char CHAR_9 = '9';
const char CHAR_0 = '0';
const std::string NO_ARG_SPACE = "No room for arguments";
const char ENDLINE = '\n';
extern const std::map<std::string, int> ARG_NUMBERS;
const char SPACE = ' ';
const std::string PLUS = "+";
const std::string MINUS = "-";
const std::string ASTERISK = "*";
const std::string SLASH = "/";
const std::string SIN = "sin";
const std::string COS = "cos";
const std::string RIGHT_ARROW = ">";
const std::string SHUTDOWN = "shutdown";
const std::string TREE_FULL = "Tree already full, cant add ";
const std::string TREE_FULL_ERR = "Equation too long, tree already full";
const std::string ENTER = "enter";
const std::string VARS = "vars";
const std::string PRINT = "print";
const std::string COMP = "comp";
const std::string JOIN = "join";
const std::string OPT = "opt";
const std::string UNKNOWN_COMMAND = "Unknown command";
const std::string WRONG_VAL_NUM = "The number of values doesnt match the number of variables";
const std::string NOT_A_NUMBER = "Cant convert to number: ";
const std::string WRONG_EQUATION = "Wrong equation input, the fixed input is: ";
const std::string WRONG_EQUATION_ERR = "Equation is incorrect";
const std::string NO_TREE = "Tree is empty";
const std::string DIV_0 = "Cant divide by 0, dividing by 1";

#endif //CONSTS_H

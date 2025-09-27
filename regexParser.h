#pragma once
#include "common.h"

enum NodeType {LITERAL, LEFT_PAR, RIGHT_PAR, CONCAT, UNION, STAR};

struct RegexNode{
    NodeType type;
    char lit;
    RegexNode* left;
    RegexNode* right;
};

string regex_to_postfix(const string& regex);
RegexNode* postfix_to_parseTree(const string& postfix);
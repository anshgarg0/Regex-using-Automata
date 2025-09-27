#include "regexParser.h"

char nodeType_to_char(NodeType x){
    if(x == CONCAT){
        return '.';
    }
    else if(x == UNION){
        return '|';
    }
    else if(x == STAR){
        return '*';
    }
    else{
        throw "INVALID NodeType for char conv";
    }
}

bool is_literal(char x){
    return (x >= 'a' && x <= 'z') || (x >= 'A' && x <= 'Z') || (x >= '0' && x <= '9');
}

int precedence(NodeType t) {
    switch(t) {
        case STAR: return 3;    // highest
        case CONCAT: return 2;
        case UNION: return 1;   // lowest
        default: return 0;
    }
}

string regex_to_postfix(const string& regex){ // Shunting Yard
    string postfix;
    stack<NodeType> ops;

    auto can_end_atom = [&](char c) {
        return is_literal(c) || c == ')' || c == '*';
    };

    auto can_begin_atom = [&](char c) {
        return is_literal(c) || c == '(';
    };

    for(int i = 0; i < regex.length(); i++){
        char curr = regex[i];

        if(is_literal(curr)){
            postfix += curr;
        }
        else if(curr == '*'){
            postfix += '*';
        }
        else if(curr == '|'){
            while(!ops.empty() && precedence(ops.top()) >= precedence(UNION)){
                postfix += nodeType_to_char(ops.top());
                ops.pop();
            }
            ops.push(UNION);
        }
        else if(curr == '('){
            ops.push(LEFT_PAR);
        }
        else if(curr == ')'){
            while(!ops.empty() && ops.top() != LEFT_PAR){
                postfix += nodeType_to_char(ops.top());
                ops.pop();
            }
            if(ops.empty() || ops.top() != LEFT_PAR){
                throw "INVALID REGEX";
            }
            ops.pop();
        }
        else{
            throw "INVALID REGEX";
        }

        if(i+1 < regex.length()){
            char next = regex[i+1];
            if(can_end_atom(curr) && can_begin_atom(next)){
                while(!ops.empty() && precedence(ops.top()) >= precedence(CONCAT)) {
                    postfix += nodeType_to_char(ops.top());
                    ops.pop();
                }
                ops.push(CONCAT);
            }
        }
    }

    while(!ops.empty()){
        if(ops.top() == LEFT_PAR) throw "INVALID REGEX";
        postfix += nodeType_to_char(ops.top());
        ops.pop();
    }

    return postfix;
}

RegexNode* postfix_to_parseTree(const string& postfix){// Parse Tree Construction
    stack<RegexNode*> A;
    for(int i = 0; i < postfix.length(); i++){
        char curr = postfix[i];
        if(is_literal(curr)){
            RegexNode* x = new RegexNode;
            x->type = LITERAL;
            x->lit = curr;
            A.push(x);
        }
        else if(curr == '*'){
            RegexNode* x = new RegexNode;
            x->type = STAR;
            if(A.empty()) throw "INVALID";
            x->left = A.top();
            A.pop();
            A.push(x);
        }
        else if(curr == '|'){
            RegexNode* x = new RegexNode;
            x->type = UNION;
            if(A.size() < 2) throw "INVALID";
            x->right = A.top();
            A.pop();
            x->left = A.top();
            A.pop();
            A.push(x);
        }
        else if(curr == '.'){
            RegexNode* x = new RegexNode;
            x->type = CONCAT;
            if(A.size() < 2) throw "INVALID";
            x->right = A.top();
            A.pop();
            x->left = A.top();
            A.pop();
            A.push(x);
        }
    }
    if(A.size()!=1) throw "INVALID";
    return A.top();
}


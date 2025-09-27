#include "common.h"
#include "regexParser.h"
#include "automata.h"

int main(){
    string x;
    cin >> x;
    string postfix = regex_to_postfix(x);
    RegexNode* parse_tree = postfix_to_parseTree(postfix);

    NFABuilder builder;
    NFAFragment A = builder.build(parse_tree);

    string input;
    cin >> input;

    while(input != "QUIT"){
        cout << "GIVEN INPUT:\t" << input << "\tRESULT:\t"<< matcher(A, input) << endl;
        cin >> input;
    }
}
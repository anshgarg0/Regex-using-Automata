#pragma once
#include "common.h"
#include "regexParser.h"


struct NFA_node {
    int id;
    bool accepting = false;
    unordered_map<char, vector<NFA_node*>> trans;

    vector<NFA_node*> eps;
};

struct NFAFragment {
    NFA_node* start;
    NFA_node* final;
};

struct NFABuilder
{
    int next_id = 0;
    vector<unique_ptr<NFA_node>> arena;
    NFA_node* mkState(bool accept = false);

    void addEdge(NFA_node* q1, char c, NFA_node* q2) {
        q1->trans[c].push_back(q2);
    }

    void addEps(NFA_node* q1, NFA_node* q2) {
        q1->eps.push_back(q2);
    }

    NFAFragment build(RegexNode* root);
};

void dump_nfa(const NFABuilder& B);

bool matcher(NFAFragment NFA, const string& test);
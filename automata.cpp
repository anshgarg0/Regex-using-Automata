#include <bits/stdc++.h>
using namespace std;
#include "automata.h"

NFA_node* NFABuilder::mkState(bool accept) {
    auto st = make_unique<NFA_node>();
    st->id = next_id++;
    st->accepting = accept;
    NFA_node* raw = st.get();
    arena.push_back(std::move(st));
    return raw;
}

    
NFAFragment NFABuilder::build(RegexNode* node) {// Thompson’s construction
    switch(node->type){
        case LITERAL:{
            NFA_node* x = mkState();
            NFA_node* y = mkState(true);
            addEdge(x, node->lit, y);
            return {x, y};
        }
        case STAR:{
            NFAFragment rest = build(node->left);
            NFA_node* x = mkState();
            NFA_node* y = mkState(true);

            rest.final->accepting = false;

            addEps(x, rest.start);
            addEps(x, y);
            addEps(rest.final, rest.start);
            addEps(rest.final, y);

            return {x,y};
        }
        case UNION:{
            NFAFragment left = build(node->left);
            NFAFragment right = build(node->right);
            NFA_node* x = mkState();
            NFA_node* y = mkState(true);

            left.final->accepting = false;
            right.final->accepting = false;

            addEps(x, left.start);
            addEps(x, right.start);
            addEps(left.final, y);
            addEps(right.final, y);

            return {x,y};
        }
        case CONCAT: {
            NFAFragment left = build(node->left);
            NFAFragment right = build(node->right);

            left.final->accepting = false;

            addEps(left.final, right.start);
            return {left.start, right.final};
        }
    }
}

void dump_nfa(const NFABuilder& B) {
    for (auto& ptr : B.arena) {
        const NFA_node* u = ptr.get();
        cout << (u->accepting ? "(A)" : "   ")
             << " q" << u->id << " : ";
        for (auto& [c, vec] : u->trans) {
            for (auto v : vec) cout << " --" << c << "--> q" << v->id;
        }
        for (auto v : u->eps) cout << " --ε--> q" << v->id;
        cout << "\n";
    }
}

bool matcher(NFAFragment NFA, const string& test){
    unordered_set<NFA_node*> curr_state;
    curr_state.insert(NFA.start);

    {
        queue<NFA_node*> q;
        unordered_set<NFA_node*> considered;
        for(NFA_node* x: curr_state) {q.push(x); considered.insert(x);}
        while(!q.empty()){
            for(auto x: q.front()->eps){
                    if(considered.find(x) == considered.end()){
                        considered.insert(x);
                        q.push(x);
                        curr_state.insert(x);
                    }
            }
            q.pop();
        }
    }

    for(int i = 0; i<test.length(); i++){
        char curr_char = test[i];
        unordered_set<NFA_node*> tmp;
        for(auto x: curr_state){
            auto it = x->trans.find(curr_char);
            if(it != x->trans.end()){
                for(auto y: (it)->second){
                    tmp.insert(y);
                }
            }
        }
        curr_state = tmp;
        queue<NFA_node*> q;
        unordered_set<NFA_node*> considered;
        for(NFA_node* x: curr_state) {q.push(x); considered.insert(x);}
        while(!q.empty()){
            for(auto x: q.front()->eps){
                    if(considered.find(x) == considered.end()){
                        considered.insert(x);
                        q.push(x);
                        curr_state.insert(x);
                    }
            }
            q.pop();
        }
        
    }
    return curr_state.find(NFA.final) != curr_state.end();
}
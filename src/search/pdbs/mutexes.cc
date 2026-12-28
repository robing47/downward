#include "mutexes.h"
#include "../task_proxy.h"
#include "pattern_database.h"
#include "types.h"
#include "../utils/logging.h"


#include <cassert>
#include <vector>
#include <iostream>

namespace pdbs {

std::vector<bool> compute_mutex_states(const TaskProxy &task_proxy, const Projection &projection){
    const Pattern &pattern = projection.get_pattern();
    int k = pattern.size();
    VariablesProxy variables = task_proxy.get_variables();

    struct MutexPair{
    int i;
    int j;
    std::vector<bool> is_mutex;
    };
    std::vector<MutexPair> pairs;

    for(int i = 0; i < k; i++){
        for(int j = i+1; j < k; j++){
        int domain_i = projection.get_domain_size(i);
        int domain_j = projection.get_domain_size(j);
        MutexPair mutexpairs{i,j,std::vector<bool>(domain_i * domain_j,false)};
        bool flag = false;

        for(int a = 0; a < domain_i; a++){
        FactProxy fact_1 = variables[pattern[i]].get_fact(a);
        for (int b = 0; b < domain_j; b++){
        FactProxy fact_2 = variables[pattern[j]].get_fact(b);
        if (fact_1.is_mutex(fact_2)){
            flag = true;
            mutexpairs.is_mutex[a * domain_j + b] = true;}}}
        if (flag){
            pairs.push_back(std::move(mutexpairs));}
        }
    }

    int nmr_states = projection.get_num_abstract_states();
    std::vector<bool> mutex_state(nmr_states, false);
    for(int rank = 0; rank < nmr_states; rank++){
        for(const MutexPair &pair : pairs){
        int a = projection.unrank(rank, pair.i);
        int b = projection.unrank(rank, pair.j);
        int dom_j = projection.get_domain_size(pair.j);
        if (pair.is_mutex[a * dom_j + b]){
            mutex_state[rank] = true;
            break;
         }
        }
        }
return mutex_state;
}}
#include "loes_pdb_ir.h"
#include "loes_pdb.h"
#include "loes.h"
#include "pattern_database.h"
#include "types.h"
#include "../utils/logging.h"

#include <cassert>
#include <memory>
#include <unordered_map>
#include <utility>
#include <vector>
#include <iostream>
#include <functional>
#include <algorithm>


namespace pdbs{
IRLOESPatternDatabase::IRLOESPatternDatabase(Projection &&projection, const std::vector<int> &distances, const std::vector<bool> &mutex_states)
    : PatternDatabase(std::move(projection), std::vector<int>()),
    needed_bits(calculate_bits(get_projection())),
    num_bits(sum_bits(needed_bits)),
    default_value(get_default_value(distances, mutex_states)){
	build_sets(distances, mutex_states);}

//index and state to bits are the same as in loes_pdb
std::vector<bool> IRLOESPatternDatabase::state_to_bits(const std::vector<int> &state) const{
	std::vector<bool> bits;
	const Projection &proj = get_projection();
	const Pattern &pattern = proj.get_pattern();
	int k = pattern.size();
	for (int i = k - 1; i >= 0; i--){
		int value = state[pattern[i]];
		for (int b = needed_bits[i] - 1; b >= 0; b--){
			bool bit = (value >> b) & 1;
			bits.push_back(bit);}}
		return bits;}

std::vector<bool> IRLOESPatternDatabase::index_to_bits(int index) const{
    std::vector<bool> bits;
    const Projection &proj = get_projection();
    int k = proj.get_pattern().size();
    for(int j = k-1; j >= 0; j--){
        int value = proj.unrank(index, j);
        for (int b = needed_bits[j] - 1; b>=0; b--){
            bool bit = (value >> b) & 1;
            bits.push_back(bit);}}
    return bits;
}

//builds the loes in sets. h-values are counted and listed in descending order based on their count
void IRLOESPatternDatabase::build_sets(const std::vector<int> &distances, const std::vector<bool> &mutex_states){
    std::unordered_map<int, int> count;
    for (size_t i = 0; i < distances.size(); i++){

		if(!mutex_states.empty() && mutex_states[i]){
            continue;}
		int h = distances[i];
        if (count.contains(h)){
            count[h] = count[h] + 1;}
        else{
            count[h] = 1;}
	}

	std::vector<std::pair<int,int>> order;
	for (auto &[h,c]: count){
	if (h != default_value){
	order.push_back(std::make_pair(c,h));}}
	std::sort(order.begin(), order.end(), std::greater<>());

	std::unordered_map<int, int> h_to_loes_sets;

	for (size_t i = 0; i < order.size(); i++){
		int h = order[i].second;
		set_values.push_back(h);
		sets.push_back(LOES(num_bits));
		h_to_loes_sets[h] = i;
	}

	for (size_t i = 0; i < distances.size(); i++){
		if (!mutex_states.empty() && mutex_states[i]){
		continue;}
		int h = distances[i];
		if (h != default_value){
		int index = h_to_loes_sets[h];
		sets[index].add_state(index_to_bits(i));
		}
	}

	for (LOES &loes: sets){
		loes.finalize_LOES();
	}

    size_t loes_bytes = 4 * set_values.size();
    for (const LOES &loes: sets){
    loes_bytes += (loes.get_finished_loes_size()+7) / 8 + loes.get_rank_index_bytes();}
    utils::g_log << "ir loes pdb: states = "<< distances.size() << " sets = " << sets.size() << " array_bytes = " << 4L * distances.size()
                 << " loes_bytes = " << loes_bytes << std::endl;
    }

int IRLOESPatternDatabase::get_value(const std::vector<int> &state) const{
	std::vector<bool> state_bits = state_to_bits(state);
	for (size_t i = 0; i < sets.size(); i++){
	if (sets[i].contains_state(state_bits)){
		return set_values[i];}}
	return default_value;}}


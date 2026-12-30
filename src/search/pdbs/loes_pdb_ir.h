#ifndef DOWNWARD_LOES_PDB_IR_H
#define DOWNWARD_LOES_PDB_IR_H

#include "loes.h"
#include "pattern_database.h"
#include "loes_pdb.h"
#include "types.h"
#include <vector>

namespace pdbs{

class IRLOESPatternDatabase : public PatternDatabase {
    std::vector<int> needed_bits;
    int num_bits;
    int default_value;
    std::vector<int> set_values; //h-values of each set
    std::vector<LOES> sets; //one loes per h-value

public:
    IRLOESPatternDatabase(Projection &&projection, const std::vector<int> &distances, const std::vector<bool> &mutex_states={});
    void build_sets(const std::vector<int> &distances, const std::vector<bool> &mutex_states);
    std::vector<bool> index_to_bits(int index) const;
    std::vector<bool> state_to_bits(const std::vector<int> &state) const;
    int get_value(const std::vector<int> &state) const override;
};
}

#endif // DOWNWARD_LOES_PDB_IR_H

#ifndef DOWNWARD_PDB_ENUMS_H
#define DOWNWARD_PDB_ENUMS_H

#include <memory>

//heuristic.h/.cc schauen
class TaskProxy;

namespace plugins {
class Feature;
}

namespace pdbs {
enum class PDBOptions {
    ARRAY,
    LOES,
    LOES_IR
};

class PatternDatabase;

void add_pdb_options_to_feature(plugins::Feature &feature);

std::shared_ptr<PatternDatabase> make_pattern_database(const std::shared_ptr<PatternDatabase> &pdb, PDBOptions pdb_option, const TaskProxy &task_proxy, bool use_mutexes);

}


#endif // DOWNWARD_PDB_ENUMS_H

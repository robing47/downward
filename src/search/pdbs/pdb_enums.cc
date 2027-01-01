#include "pdb_enums.h"
#include "loes_pdb.h"
#include "loes_pdb_ir.h"
#include "pattern_database.h"
#include "../plugins/plugin.h"
#include "../utils/logging.h"
#include "mutexes.h"
#include "../task_proxy.h"


namespace pdbs {

void add_pdb_options_to_feature(plugins::Feature &feature){
    feature.add_option<pdbs::PDBOptions>("variant", "how the pdb is stored", "array");
    feature.add_option<bool>("mutexes", "do not store abstract states that violate a mutex (only for loes variants)", "false");
}

std::shared_ptr<PatternDatabase> make_pattern_database(const std::shared_ptr<PatternDatabase> &pdb, PDBOptions pdb_option, const TaskProxy &task_proxy, bool use_mutexes) {
std::vector<bool> mutex_states;
if (use_mutexes && pdb_option != PDBOptions::ARRAY) {
    mutex_states = compute_mutex_states(task_proxy, pdb->get_projection());
}
switch (pdb_option) {
    case PDBOptions::ARRAY:
	utils::g_log << "array pdb: states = "<<pdb->get_size()<<" array_bytes = " << 4L * pdb->get_size()<<std::endl;
        return pdb;
    case PDBOptions::LOES:
	utils::g_log << "using standard loes"<<std::endl;
        return std::make_shared<LOESPatternDatabase>(Projection(pdb->get_projection()), pdb->get_distances(), mutex_states);

    case PDBOptions::LOES_IR:
	utils::g_log << "using inverse relation variant loes"<<std::endl;
        return std::make_shared<IRLOESPatternDatabase>(Projection(pdb->get_projection()), pdb->get_distances(), mutex_states);
    }

    return pdb;
}

//registers the enum so it can be used as an option
static plugins::TypedEnumPlugin<PDBOptions> enum_plugin(
    {{"array", "store the h-values in an array"},
     {"loes", "store states in an loes"},
    {"loes_ir", "store states in loes (inverse relation variant)"}});

}



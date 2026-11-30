#include "pdb_enums.h"
#include "loes_pdb.h"
#include "loes_pdb_ir.h"
#include "pattern_database.h"
#include "../plugins/plugin.h"


namespace pdbs {

extern void add_pdb_options_to_feature(plugins::Feature &feature){
    feature.add_option<pdbs::PDBOptions>("representation", "how the pdb is stored", "array");
}

std::shared_ptr<PatternDatabase> make_pattern_database(const std::shared_ptr<PatternDatabase> &pdb, PDBOptions pdb_option) {
    switch (pdb_option) {
    case PDBOptions::ARRAY:
        return pdb;
    case PDBOptions::LOES:
        return std::make_shared<LOESPatternDatabase>(Projection(pdb->get_projection()), pdb->get_distances());

    case PDBOptions::LOES_IR:
        return std::make_shared<IRLOESPatternDatabase>(Projection(pdb->get_projection()), pdb->get_distances());
    }

    return pdb;
}

//registers the enum so it can be used as an option
static plugins::TypedEnumPlugin<PDBOptions> enum_plugin(
    {{"array", "store the h-values in an array"},
     {"loes", "store states in an loes"},
    {"ir_loes", "store states in loes (inverse relation variant)"}});

}



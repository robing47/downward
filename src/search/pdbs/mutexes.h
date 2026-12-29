#ifndef MUTEXES_H
#define MUTEXES_H

#include <vector>

class TaskProxy;

namespace pdbs {
class Projection;
class PatternDatabase;
class PDBOption;

std::vector<bool> compute_mutex_states(const TaskProxy &task_proxy,
                                       const Projection &projection);

void log_mutex(const TaskProxy &task_proxy, const PatternDatabase &pdb, bool use_mutexes);


}

#endif
#ifndef MUTEXES_H
#define MUTEXES_H

#include <vector>

class TaskProxy;

namespace pdbs {
class Projection;

std::vector<bool> compute_mutex_states(const TaskProxy &task_proxy,
                                       const Projection &projection);
}

#endif
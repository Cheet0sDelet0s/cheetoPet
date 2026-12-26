#include "BehaviorTree.h"

namespace bt {

Status Sequence::tick() {
    for (Behavior& behavior : behaviors) {
        if (!behavior.run) {
            return FAILURE;
        }

        Status result = behavior.run();
        if (result != SUCCESS) {
            return result;
        }
    }
    return SUCCESS;
}

Status Selector::tick() {
    for (Sequence& child : children) {
        Status result = child.tick();
        if (result == SUCCESS) {
            return SUCCESS;
        }
        if (result == RUNNING) {
            return RUNNING;
        }
    }
    return FAILURE;
}

}

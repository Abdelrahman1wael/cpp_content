// Y03. Finite State Machine - Guided Therapy Session Lifecycle
// CerebraCare Context: Enforce safe transitions across a Cerebral Palsy rehab
//   session: Idle -> Warmup -> ActiveTraining -> Cooldown -> Completed.
// Concepts: enum class states, transition validation, explicit state machine
// Complexity: O(1) per state transition.

#include <iostream>
#include <string>

enum class SessionState { Idle, Warmup, ActiveTraining, Cooldown, Completed };

class TherapySessionFSM {
private:
    SessionState state = SessionState::Idle;

public:
    std::string stateName() const {
        switch (state) {
            case SessionState::Idle:           return "Idle";
            case SessionState::Warmup:         return "Warmup";
            case SessionState::ActiveTraining: return "ActiveTraining";
            case SessionState::Cooldown:       return "Cooldown";
            case SessionState::Completed:      return "Completed";
        }
        return "Unknown";
    }

    bool advance(SessionState next) {
        bool valid = (state == SessionState::Idle && next == SessionState::Warmup) ||
                     (state == SessionState::Warmup && next == SessionState::ActiveTraining) ||
                     (state == SessionState::ActiveTraining && next == SessionState::Cooldown) ||
                     (state == SessionState::Cooldown && next == SessionState::Completed);
        if (!valid) {
            std::cout << "Blocked invalid transition: " << stateName() << "\n";
            return false;
        }
        state = next;
        std::cout << "Transitioned -> " << stateName() << "\n";
        return true;
    }
};

int main() {
    TherapySessionFSM fsm;
    fsm.advance(SessionState::ActiveTraining); // Blocked (must Warmup first)
    fsm.advance(SessionState::Warmup);
    fsm.advance(SessionState::ActiveTraining);
    fsm.advance(SessionState::Cooldown);
    fsm.advance(SessionState::Completed);
    return 0;
}

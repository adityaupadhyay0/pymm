#pragma once

#include "types.hpp"
#include <vector>
#include <string>

class MarkovModel {
private:
    Matrix transition_matrix_;
    Vector initial_distribution_;
    std::vector<std::string> state_names_;

public:
    MarkovModel(int num_states);
    void setTransitionMatrix(const Matrix& matrix);
    void setInitialDistribution(const Vector& dist);
    Vector getStationaryDistribution() const;
    StateSequence simulate(int length, int seed = -1) const;
    StateSequence predictSequence(int current_state, int steps) const;
    double getTransitionProbability(int from, int to) const;
    void normalizeTransitions();
    bool isValid() const;
};

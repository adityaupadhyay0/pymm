#pragma once

#include "types.hpp"
#include <vector>
#include <string>

class HiddenMarkovModel {
private:
    Matrix transition_matrix_;      // A: hidden state transitions
    Matrix emission_matrix_;        // B: observation probabilities
    Vector initial_distribution_;   // π: initial state distribution
    std::vector<std::string> hidden_state_names_;
    std::vector<std::string> observation_names_;

public:
    HiddenMarkovModel(int num_hidden_states, int num_observations);

    // Core HMM algorithms
    double forward(const ObservationSequence& observations, Matrix& alpha) const;
    double backward(const ObservationSequence& observations, Matrix& beta) const;
    StateSequence viterbi(const ObservationSequence& observations) const;
    double logLikelihood(const ObservationSequence& observations) const;

    // Training
    void trainBaumWelch(const std::vector<ObservationSequence>& sequences,
                         int max_iterations = 100, double tolerance = 1e-6);
    void initializeRandom(int seed = -1);
    void initializeUniform();
    void initializeFromData(const std::vector<ObservationSequence>& sequences);

    // Getters/Setters
    void setTransitionMatrix(const Matrix& matrix);
    void setEmissionMatrix(const Matrix& matrix);
    void setInitialDistribution(const Vector& dist);
    Matrix getTransitionMatrix() const;
    Matrix getEmissionMatrix() const;
    Vector getInitialDistribution() const;
};

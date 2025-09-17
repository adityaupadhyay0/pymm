#pragma once

#include <vector>
#include <Eigen/Dense>

// Common type definitions for PyHMM
using Matrix = Eigen::MatrixXd;
using Vector = Eigen::VectorXd;
using StateSequence = std::vector<int>;
using ObservationSequence = std::vector<int>;

#include <pybind11/pybind11.h>
#include "MarkovModel.hpp"
#include "HiddenMarkovModel.hpp"

namespace py = pybind11;

PYBIND11_MODULE(pyhmm_core, m) {
    m.doc() = "Python bindings for the PyHMM C++ core library";

    // Bindings for MarkovModel class will go here

    // Bindings for HiddenMarkovModel class will go here
}

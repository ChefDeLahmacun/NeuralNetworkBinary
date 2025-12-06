#include <iostream>
#include "NeuralNetwork.h"

using namespace std;

int main() {
    ANN network1({3, 4, 2});

    vector<vector<double>> input_data = {{0.5}, {0.3}, {0.8}};
    Matrix input(input_data);

    cout << "Input data to 3 4 2 network:" << endl;
    input.print_matrix();

    Matrix output = network1.feedforward(input); //start with the input and finish with the output
    cout << endl << "The output data of the network:" << endl;
    output.print_matrix();

    //test argmax, bcs why not
    Matrix outputTest(3, 1, false);
    outputTest.data = {{0.3}, {0.9}, {0.7}};
    cout << "argmax to {{0.3}, {0.9}, {0.7}} is " << nn_utils::argmax(outputTest) << endl;

    return 0;
}
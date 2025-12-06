#include <iostream>
#include "NeuralNetwork.h"
#include <cmath>      

using namespace std;

int main() {
    ANN network({2, 3, 1});

    vector<vector<double>> input_data = {{0.5}, {0.3}};
    Matrix input(input_data);

    vector<vector<double>> target_data = {{0.8}};
    Matrix target(target_data);

    double learning_rate = 0.5;
    int total_epochs = 1000;
    int printInterval = 100;
    double successThreshold = 0.0000001;
    cout << "Training a 2 3 1 network" << endl << "2 inputs, 3 hiddens, 1 outputs" << endl << endl;

    Matrix outputBefore = network.feedforward(input);
    cout << endl << "Input:" << endl;
    input.print_matrix();
    cout << endl << "Target output:" << endl;
    target.print_matrix();
    cout << endl << "Output before training:" << endl;
    outputBefore.print_matrix();
    double before_error = abs(target.data[0][0] - outputBefore.data[0][0]);
    cout << "Error before training = " << before_error << endl;
    cout << endl << "Begin training:" << endl;

    for(int i = 1; i <= total_epochs; i++) {
        network.feedforward(input);
        double loss = network.update(target, learning_rate);

        Matrix current_output = network.feedforward(input);

        double current_error = abs(target.data[0][0] - current_output.data[0][0]);
        
        if(i % printInterval == 0) {
            cout << "EPOCH " << i << ", Current Loss: " << fixed << setprecision(6) << loss << endl;
        }

        if(current_error < successThreshold) {
            cout << "Target achieved in " << i << " epochs." << endl;
            break;
        }

    }

    Matrix final_output = network.feedforward(input);
    double final_error = abs(target.data[0][0] - final_output.data[0][0]);
    
    cout << endl << "Training Completed" << endl;
    cout << "Final output: " << final_output.data[0][0] << endl;
    cout << "Target: " << target.data[0][0] << endl;
    cout << "Final error: " << final_error << endl;
    cout << "Error reduction: " << (before_error - final_error) << endl;
    
    if (final_error < 0.1) {
        cout << "Network learned the pattern" << endl;
    } else {
        cout << "Training incomplete, try more epochs or adjust learning rate" << endl;
    }

    return 0;
}
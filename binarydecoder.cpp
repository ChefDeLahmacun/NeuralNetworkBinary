#include <iostream>
#include "NeuralNetwork.h"
#include <vector>
#include <iomanip>

using namespace std;

int main() {
    cout << " 4 bit decoder:" << endl;

    ANN network({4, 8, 16});
    double learning_rate = 0.2;
    int max_epochs = 15000;
    
    cout << "4 inputs 8 hiddens 16 outputs" << endl;

    for(int epoch = 1; epoch <= max_epochs; epoch++) {
        double total_loss = 0;
        int correct = 0;
        
        for(int i = 0; i < 16; i++) {
            int bit0 = i%2;
            int bit1 = i/2%2;
            int bit2 = i/4%2;
            int bit3 = i/8;

            Matrix input({{(double)bit3}, {(double)bit2}, {(double)bit1}, {(double)bit0}});

            Matrix target(16, 1, false);
            target.data[i][0] = 1.0;

            //train the NN
            network.feedforward(input);
            total_loss += network.update(target, learning_rate);

            Matrix output = network.feedforward(input);
            
            if(nn_utils::argmax(output) == i) {
                if(output.data[i][0] > 0.9) {
                    correct++;
                }
            }

        }

        if(epoch % 1000 == 0) {
            cout << "Epoch " << epoch << ": " << correct << "/16 correct, total loss: " << total_loss << endl;
        }

        if(correct == 16) {
            cout << "Results are good enough, finished training." << endl;
            break;
        }
    }

    cout << endl << endl << endl << "Lets Test:" << endl;
    for (int i = 0; i < 16; i++) {
        int bit3 = i / 8;
        int bit2 = i / 4 % 2;
        int bit1 = i / 2 % 2;
        int bit0 = i % 2;
        
        Matrix input({{(double)bit3}, {(double)bit2}, {(double)bit1}, {(double)bit0}});
        Matrix output = network.feedforward(input);

        cout << "Input: " << i << " as decimal, " << bit3 << bit2 << bit1 << bit0 << " as binary" << endl;
        cout << "Output:" << endl;
        for(int j = 0; j < 16; j++) {
            cout << j << "-   " << output.data[j][0] << endl;
        }        
    }
    return 0;
}
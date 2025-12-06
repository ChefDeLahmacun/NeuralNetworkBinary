/*
@Filename: NeuralNetwork.cpp
@Author: Ivan Ling (ivan.ling@soton.ac.uk)
@Version: 1.2

@Date: 27/10/2025
@copyright Copyright (c) 2025
*/


#include "NeuralNetwork.h"
#include <cmath>      

using namespace std;


//A layer refers to the neurons in a single layer
//Each will have their own wieghts and biases
// Typo here hahaha

Layer::Layer(int input_size, int output_size)
{
	weights = Matrix(output_size, input_size, true);
	bias = Matrix(output_size, 1, true);
}

Layer::Layer() {}


ANN::ANN(vector<int> sizes)
{
	layerSizes = sizes;

	for(int i = 0; i < sizes.size() - 1; i++) { //sizes.size() - 1 because for 3 layers, there are 2 connection layers
		int inputNum = sizes[i];
		int outputNum = sizes[i+1];
		layers.push_back(Layer(inputNum, outputNum));
	}
}

Matrix ANN::feedforward(Matrix input)
{
	activations.clear();
	activations.push_back(input); //First activation layer is always the input
	Matrix current_activation = input;
	
	// TODO: Iterate across all the layers, calculate the activations and use it as the input to the next layer. 
	for(int i = 0; i < layers.size(); i++) {
		Matrix weightedSum = layers[i].weights * current_activation + layers[i].bias;
		current_activation = nn_utils::sigmoid(weightedSum);
		activations.push_back(current_activation);
	}
	
	return current_activation;
}

double ANN::update(Matrix target, double training_rate)
{
	Matrix output = activations.back();
	Matrix error = target - output;

	//calculations explained in the logbook
	double absError = 0;
	for(int i = 0; i < error.getRows(); i++) {
		for(int j = 0; j < error.getCol(); j++) {
			absError += error.data[i][j] * error.data[i][j];
		}
	}

	absError /= (error.getRows() * error.getCol());

	//Whole process on logbook
	Matrix next_error = error;

	for(int i = layers.size() - 1; i >= 0; i--) {

		Matrix current_activasion = activations[i+1];

		Matrix derivative = nn_utils::dsigmoid(current_activasion);

		Matrix gradient = derivative.element_multiply(next_error);
		gradient = gradient * training_rate;

		Matrix previous_activation = activations[i];
		Matrix transposed_previous_activation = previous_activation.transpose();

		Matrix delta_weights = gradient * transposed_previous_activation;

		layers[i].weights = layers[i]. weights + delta_weights;
		layers[i].bias = layers[i].bias + gradient;

		Matrix transposed_weights = layers[i].weights.transpose();
		next_error = transposed_weights * next_error;
	}

	return absError;
}


// Utility functions for ANN
Matrix nn_utils::sigmoid(const Matrix& m)
{
	vector<vector<double>> result_data(m.getRows(), vector<double>(m.getCol()));
	for (int i = 0; i < m.getRows(); ++i)
	{
		for (int j = 0; j < m.getCol(); ++j)
		{
			result_data[i][j] = 1.0 / (1.0 + exp(-m.data[i][j]));
		}
	}
	return Matrix(result_data);
}

Matrix nn_utils::dsigmoid(const Matrix& m)
{
	vector<vector<double>> result_data(m.getRows(), vector<double>(m.getCol()));
	for (int i = 0; i < m.getRows(); ++i)
	{
		for (int j = 0; j < m.getCol(); ++j)
		{
			result_data[i][j] = m.data[i][j] * (1.0 - m.data[i][j]);
		}
	}
	return Matrix(result_data);
}

int nn_utils::argmax(const Matrix& m)
{
	if (m.getCol() != 1)
	{
		cout<< "argmax only supports 1-column matrices!";
	}
	double max_val = -99999;
	int max_idx = 0;
	for (int i = 0; i < m.getRows(); i++)
	{
		if (m.data[i][0] > max_val)
		{
			max_val = m.data[i][0];
			max_idx = i;
		}
	}
	return max_idx;
}

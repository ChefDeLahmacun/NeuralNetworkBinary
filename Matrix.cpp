/*
@Filename: Matrix.cpp
@Author: Ivan Ling (ivan.ling@soton.ac.uk)
@Version: 1.0

@Date: 27/10/2025
@copyright Copyright (c) 2025
*/


#include "matrix.h"
#include <cstdlib> // For rand() and RAND_MAX

Matrix::Matrix()
{
	rows = 0;
	col = 0;
	data = {};
}

Matrix::Matrix(vector<vector<double>> d)
{
	if(d.empty()) {
		rows = 0;
		col = 0;
		data = {};
		return;
	}

	rows = d.size();
	col = d[0].size();
	data = d;
}

Matrix::Matrix(int r, int c, bool isRandom)
{
	rows = r;
	col = c;
	data.resize(r, vector<double>(c));

	if(isRandom) {
		for(int i = 0; i <  r; i++) {
			for(int j = 0; j < c; j++) {
				data[i][j] = rand() / (RAND_MAX + 1.0);
			}
		}
	}

	else { //be careful, should be initialized or the model won't learn due to 0 weights
		for(int i = 0; i < r; i++) {
			for(int j = 0; j < c; j++) {
				data[i][j] = 0.0;
			}
		}
	}
}

int Matrix::getRows() const { return rows; }
int Matrix::getCol() const { return col; }
vector<vector<double>> Matrix::getData() const { return data; }

void Matrix::print_matrix() const
{
	for(int i = 0; i < this->rows; i++) {
		for(int j = 0; j < this->col; j++) {
			cout << fixed << setprecision(4) << this->data[i][j] << " "; // got hekp on this one from AI bc I didn't think of precision
		}
		cout << endl;
	}
}

Matrix Matrix::operator*(const Matrix& mat) const
{
	if(this->col != mat.getRows()) {
		return Matrix();
	}

	Matrix result(this->rows, mat.getCol(), false);

	for(int i = 0; i < this->rows; i++) {
		for(int j = 0; j < mat.getCol(); j++) {
			double sum = 0;

			for(int k = 0; k < this->col; k++) {
				sum += this->data[i][k] * mat.data[k][j];
			}

			result.data[i][j] = sum;
		}
	}

	return result;
}

Matrix Matrix::operator+(const Matrix& mat) const
{
	if(this->rows != mat.getRows() || this->col != mat.getCol()) {
		return Matrix();
	}

	Matrix result(rows, col, false);

	for(int i = 0; i < rows; i++) {
		for(int j = 0; j < col; j++) {
			result.data[i][j] = this->data[i][j] + mat.data[i][j];
		}
	}

	return result;
}

Matrix Matrix::operator-(const Matrix& mat) const
{
	if(this->rows != mat.getRows() || this->col != mat.getCol()) {
		return Matrix();
	}

	Matrix result(rows, col, false);

	for(int i = 0; i < rows; i++) {
		for(int j = 0; j < col; j++) {
			result.data[i][j] = this->data[i][j] - mat.data[i][j];
		}
	}

	return result;
}

Matrix Matrix::operator*(double num) const
{
	Matrix result(this->rows, this->col, false);
	for(int i = 0; i < this->rows; i++) {
		for(int j = 0; j < this->col; j++) {
			result.data[i][j] = num * this->data[i][j];
		}
	}
	return result;
}

Matrix Matrix::transpose() const
{
	Matrix result(this->col, this->rows, false);
	
	for(int i = 0; i < this->rows; i++) {
		for(int j = 0; j < this->col; j++) {
			result.data[j][i] = this->data[i][j];
		}
	}
	return result;
}

Matrix Matrix::element_multiply(const Matrix& mat) const
{
	if(this->rows != mat.getRows() || this->col != mat.getCol()) {
		return Matrix();
	}

	Matrix result(this->rows, this->col, false);

	for(int i = 0; i < this->rows; i++) {
		for(int j = 0; j < this->col; j++) {
			result.data[i][j] = this->data[i][j] * mat.data[i][j];
		}
	}

	return result;
}
#include <iostream>
#include "matrix.h"

using namespace std;

int main() {
    Matrix mat1(3, 3, true); //test a 3x3 random matrix
    cout << endl << "3x3 random matrix:" << endl;
    mat1.print_matrix();

    vector<vector<double>> tempMat = {{1,2,3}, {4, 5, 6}, { 7, 8, 9}};
    Matrix mat2(tempMat);
    cout << endl << "3x3 non-random matrix:" << endl;
    mat2.print_matrix();

    Matrix mat3 = mat1*mat2;
    cout << endl << "Matrix 1 * Matrix 2 = " << endl;
    mat3.print_matrix();

    Matrix mat4 = mat2.transpose();
    cout << endl << "Matrix 2 transposed:" << endl;
    mat4.print_matrix();

    Matrix mat5 = mat1 + mat2;
    cout << endl << "Matrix 1 + Matrix 2 = " << endl;
    mat5.print_matrix(); 

    return 0;
}
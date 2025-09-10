#include <iostream>
#include <fstream>

double determinant(double** matrix, int n);
bool invert(double** matrix, int n, double** result);

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "error";
        return 1;
    }

    const char* arg = argv[1];
    const char* inFile = argv[2];
    const char* outFile = argv[3];

    double** matrix = nullptr;
    int rows = 0;
    int cols = 0;

    std::ifstream infile(inFile);
    if (!infile) {
        std::cerr << "error";
        return 4;
    }

    infile >> rows >> cols;
    matrix = new double*[rows];
    for (int i = 0; i < rows; ++i) {
        matrix[i] = new double[cols];
        for (int j = 0; j < cols; ++j) {
            infile >> matrix[i][j];
        }
    }
    infile.close();

    if (rows != cols) {
        std::ofstream outfile(outFile);
        if (!outfile) {
            std::cerr << "error";
            for (int i = 0; i < rows; ++i) {
                delete[] matrix[i];
            }
            delete[] matrix;
            return 2;
        }
        outfile << "error";
        outfile.close();

        for (int i = 0; i < rows; ++i) {
            delete[] matrix[i];
        }
        delete[] matrix;
        return 0;
    }

    std::ofstream output(outFile);
    if (std::string(arg) == "-det") {
        double det = determinant(matrix, rows);
        if (det == 0) {
            output << 0;
        } else {
            output << det << "\n";
        }
    } else if (std::string(arg) == "-inv") {
        double** inverse = new double*[rows];
        for (int i = 0; i < rows; ++i) {
            inverse[i] = new double[cols];
        }

        bool flag = invert(matrix, rows, inverse);
        if (flag) {
            output << rows << " " << cols << "\n";
            for (int i = 0; i < rows; ++i) {
                for (int j = 0; j < cols; ++j) {
                    output << inverse[i][j] << " ";
                }
                output << "\n";
            }
        } else {
            output << "singular";
        }

        for (int i = 0; i < rows; ++i) {
            delete[] inverse[i];
        }
        delete[] inverse;
    } else {
        output << "error";
    }

    for (int i = 0; i < rows; ++i) {
        delete[] matrix[i];
    }
    delete[] matrix;

    return 0;
}

double determinant(double** matrix, int n) {
    double det = 1.0;
    double** tempMatrix = new double*[n];
    for (int i = 0; i < n; ++i) {
        tempMatrix[i] = new double[n];
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            tempMatrix[i][j] = matrix[i][j];
        }
    }

    for (int i = 0; i < n; ++i) {
        int maxRow = i;
        for (int k = i + 1; k < n; ++k) {
            if (std::abs(tempMatrix[k][i]) > std::abs(tempMatrix[maxRow][i])) {
                maxRow = k;
            }
        }

        if (i != maxRow) {
            for (int j = 0; j < n; ++j) {
                double temp = tempMatrix[i][j];
                tempMatrix[i][j] = tempMatrix[maxRow][j];
                tempMatrix[maxRow][j] = temp;
            }
            det = -det;
        }

        if (tempMatrix[i][i] == 0) {
            for (int j = 0; j < n; ++j) {
                delete[] tempMatrix[j];
            }
            delete[] tempMatrix;
            return 0;
        }

        for (int k = i + 1; k < n; ++k) {
            double factor = tempMatrix[k][i] / tempMatrix[i][i];
            for (int j = i; j < n; ++j) {
                tempMatrix[k][j] -= factor * tempMatrix[i][j];
            }
        }

        det *= tempMatrix[i][i];
    }

    for (int i = 0; i < n; ++i) {
        delete[] tempMatrix[i];
    }
    delete[] tempMatrix;

    return det;
}

bool invert(double** matrix, int n, double** result) {
    double** tempMatrix1 = new double*[n];
    double** tempMatrix2 = new double*[n];

    for (int i = 0; i < n; ++i) {
        tempMatrix1[i] = new double[n];
        tempMatrix2[i] = new double[n];
        for (int j = 0; j < n; ++j) {
            tempMatrix2[i][j] = (i == j) ? 1.0 : 0.0;
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            tempMatrix1[i][j] = matrix[i][j];
        }
    }

    for (int i = 0; i < n; ++i) {
        int maxRow = i;
        for (int k = i + 1; k < n; ++k) {
            if (std::abs(tempMatrix1[k][i]) > std::abs(tempMatrix1[maxRow][i])) {
                maxRow = k;
            }
        }

        if (i != maxRow) {
            for (int j = 0; j < n; ++j) {
                double temp = tempMatrix1[i][j];
                tempMatrix1[i][j] = tempMatrix1[maxRow][j];
                tempMatrix1[maxRow][j] = temp;
                temp = tempMatrix2[i][j];
                tempMatrix2[i][j] = tempMatrix2[maxRow][j];
                tempMatrix2[maxRow][j] = temp;
            }
        }

        if (tempMatrix1[i][i] == 0) {
            for (int j = 0; j < n; ++j) {
                delete[] tempMatrix1[j];
                delete[] tempMatrix2[j];
            }
            delete[] tempMatrix1;
            delete[] tempMatrix2;
            return false;
        }

        double firstTry = tempMatrix1[i][i];
        for (int j = 0; j < n; ++j) {
            tempMatrix1[i][j] /= firstTry;
            tempMatrix2[i][j] /= firstTry;
        }

        for (int k = 0; k < n; ++k) {
            if (k != i) {
                double factor = tempMatrix1[k][i];
                for (int j = 0; j < n; ++j) {
                    tempMatrix1[k][j] -= factor * tempMatrix1[i][j];
                    tempMatrix2[k][j] -= factor * tempMatrix2[i][j];
                }
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            result[i][j] = tempMatrix2[i][j];
        }
    }

    for (int i = 0; i < n; ++i) {
        delete[] tempMatrix1[i];
        delete[] tempMatrix2[i];
    }
    delete[] tempMatrix1;
    delete[] tempMatrix2;

    return true;
}

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <omp.h>

// Constante para el número de elementos del arreglo
const int arraySize = 1000000;

int main(){
  std::srand(static_cast<unsigned int>(std::time(nullptr)));

  // Crear los "arreglos" usando std::vector
  std::vector<int> arrayA(arraySize), arrayB(arraySize), arraySum(arraySize);

  // Llenado valores aleatorios
  for (int index = 0; index < arraySize; ++index){
    arrayA[index] = std::rand() % 100;
    arrayB[index] = std::rand() % 100;
  }

// Suma paralela de los arreglos A y B en C
#pragma omp parallel for
  for (int index = 0; index < arraySize; ++index){
    arraySum[index] = arrayA[index] + arrayB[index];
  }

  // Imprimir 10 elementos para comprobar el resultado
  int elementsToShow = 10;
  if (elementsToShow > arraySize){
    elementsToShow = arraySize;
  }

  std::cout << "Mostrando " << elementsToShow
            << " elementos de los arreglos (formato tabla):\n\n";

  // Encabezado de la tabla
  std::cout << std::left
            << std::setw(8) << "Index"
            << std::setw(12) << "ArrayA"
            << std::setw(12) << "ArrayB"
            << std::setw(12) << "ArraySum"
            << "Operacion" << '\n';

  std::cout << std::string(54, '-') << '\n';

  // Filas de la tabla
  for (int index = 0; index < elementsToShow; ++index){
    std::cout << std::left
              << std::setw(8) << index
              << std::setw(12) << arrayA[index]
              << std::setw(12) << arrayB[index]
              << std::setw(12) << arraySum[index]
              << arrayA[index] << " + " << arrayB[index]
              << " = " << arraySum[index]
              << '\n';
  }
  return 0;
}

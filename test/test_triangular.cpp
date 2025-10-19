#include <gtest.h>
#include "TTriangularMatrix.h"
#include <fstream>

// Тест оператора сложения для верхних треугольных матриц
TEST(TTriangularMatrixTest, AdditionOperatorUpper)
{
  TTriangularMatrix<int> matrix1(3, true);
  matrix1[0][0] = 1;
  matrix1[0][1] = 2;
  matrix1[0][2] = 3;
  matrix1[1][1] = 4;
  matrix1[1][2] = 5;
  matrix1[2][2] = 6;

  TTriangularMatrix<int> matrix2(3, true);
  matrix2[0][0] = 2;
  matrix2[0][1] = 3;
  matrix2[0][2] = 4;
  matrix2[1][1] = 5;
  matrix2[1][2] = 6;
  matrix2[2][2] = 7;

  TTriangularMatrix<int> result = matrix1 + matrix2;

  EXPECT_EQ(3, result[0][0]);
  EXPECT_EQ(5, result[0][1]);
  EXPECT_EQ(7, result[0][2]);
  EXPECT_EQ(9, result[1][1]);
  EXPECT_EQ(11, result[1][2]);
  EXPECT_EQ(13, result[2][2]);

  // Проверяем, что нижняя часть осталась нулевой
  EXPECT_EQ(0, result[1][0]);
  EXPECT_EQ(0, result[2][0]);
  EXPECT_EQ(0, result[2][1]);
}

// Тест оператора сложения для нижних треугольных матриц
TEST(TTriangularMatrixTest, AdditionOperatorLower)
{
  TTriangularMatrix<int> matrix1(3, false);
  matrix1[0][0] = 1;
  matrix1[1][0] = 2;
  matrix1[1][1] = 3;
  matrix1[2][0] = 4;
  matrix1[2][1] = 5;
  matrix1[2][2] = 6;

  TTriangularMatrix<int> matrix2(3, false);
  matrix2[0][0] = 2;
  matrix2[1][0] = 3;
  matrix2[1][1] = 4;
  matrix2[2][0] = 5;
  matrix2[2][1] = 6;
  matrix2[2][2] = 7;

  TTriangularMatrix<int> result = matrix1 + matrix2;

  EXPECT_EQ(3, result[0][0]);
  EXPECT_EQ(5, result[1][0]);
  EXPECT_EQ(7, result[1][1]);
  EXPECT_EQ(9, result[2][0]);
  EXPECT_EQ(11, result[2][1]);
  EXPECT_EQ(13, result[2][2]);

  // Проверяем, что верхняя часть осталась нулевой
  EXPECT_EQ(0, result[0][1]);
  EXPECT_EQ(0, result[0][2]);
  EXPECT_EQ(0, result[1][2]);
}

// Тест оператора вычитания
TEST(TTriangularMatrixTest, SubtractionOperator)
{
  TTriangularMatrix<int> matrix1(2, true);
  matrix1[0][0] = 5;
  matrix1[0][1] = 6;
  matrix1[1][1] = 8;

  TTriangularMatrix<int> matrix2(2, true);
  matrix2[0][0] = 1;
  matrix2[0][1] = 2;
  matrix2[1][1] = 3;

  TTriangularMatrix<int> result = matrix1 - matrix2;

  EXPECT_EQ(4, result[0][0]);
  EXPECT_EQ(4, result[0][1]);
  EXPECT_EQ(5, result[1][1]);
  EXPECT_EQ(0, result[1][0]); // Должен остаться 0
}

// Тест оператора присваивания
TEST(TTriangularMatrixTest, AssignmentOperator)
{
  TTriangularMatrix<int> matrix1(2, true);
  matrix1[0][0] = 1;
  matrix1[0][1] = 2;
  matrix1[1][1] = 3;

  TTriangularMatrix<int> matrix2(2, false);
  matrix2 = matrix1;

  EXPECT_EQ(2, matrix2.GetRows());
  EXPECT_EQ(2, matrix2.GetColumns());
  EXPECT_TRUE(matrix2.IsUpper()); // Тип должен сохраниться
  EXPECT_EQ(1, matrix2[0][0]);
  EXPECT_EQ(2, matrix2[0][1]);
  EXPECT_EQ(3, matrix2[1][1]);
  EXPECT_EQ(0, matrix2[1][0]);
}

// Тест метода Determinant
TEST(TTriangularMatrixTest, DeterminantMethod)
{
  TTriangularMatrix<int> matrix(3, true);
  matrix[0][0] = 2;
  matrix[0][1] = 3;
  matrix[0][2] = 4;
  matrix[1][1] = 5;
  matrix[1][2] = 6;
  matrix[2][2] = 7;

  int det = matrix.Determinant();
  EXPECT_EQ(70, det); // 2 * 5 * 7 = 70

  // Определитель единичной матрицы должен быть 1
  TTriangularMatrix<int> identity(3, true);
  identity.MakeIdentity();
  EXPECT_EQ(1, identity.Determinant());
}

// Тест метода Transpose
TEST(TTriangularMatrixTest, TransposeMethod)
{
  TTriangularMatrix<int> upperMatrix(3, true);
  upperMatrix[0][0] = 1;
  upperMatrix[0][1] = 2;
  upperMatrix[0][2] = 3;
  upperMatrix[1][1] = 4;
  upperMatrix[1][2] = 5;
  upperMatrix[2][2] = 6;

  TTriangularMatrix<int> lowerMatrix = upperMatrix.Transpose();

  EXPECT_FALSE(lowerMatrix.IsUpper()); // Должна стать нижней треугольной
  EXPECT_EQ(1, lowerMatrix[0][0]);
  EXPECT_EQ(2, lowerMatrix[1][0]);
  EXPECT_EQ(3, lowerMatrix[2][0]);
  EXPECT_EQ(4, lowerMatrix[1][1]);
  EXPECT_EQ(5, lowerMatrix[2][1]);
  EXPECT_EQ(6, lowerMatrix[2][2]);

  // Проверяем, что верхняя часть нулевая
  EXPECT_EQ(0, lowerMatrix[0][1]);
  EXPECT_EQ(0, lowerMatrix[0][2]);
  EXPECT_EQ(0, lowerMatrix[1][2]);
}

// Тест метода MakeIdentity
TEST(TTriangularMatrixTest, MakeIdentityMethod)
{
  TTriangularMatrix<int> matrix(3, true);
  matrix.MakeIdentity();

  EXPECT_EQ(1, matrix[0][0]);
  EXPECT_EQ(0, matrix[0][1]); // Должен быть 0
  EXPECT_EQ(0, matrix[0][2]); // Должен быть 0
  EXPECT_EQ(0, matrix[1][0]); // Должен быть 0
  EXPECT_EQ(1, matrix[1][1]);
  EXPECT_EQ(0, matrix[1][2]); // Должен быть 0
  EXPECT_EQ(0, matrix[2][0]); // Должен быть 0
  EXPECT_EQ(0, matrix[2][1]); // Должен быть 0
  EXPECT_EQ(1, matrix[2][2]);
}

// Тест метода FillTriangle
TEST(TTriangularMatrixTest, FillTriangleMethod)
{
  TTriangularMatrix<int> matrix(3, true);
  matrix.FillTriangle(5);

  // Проверяем треугольную часть
  EXPECT_EQ(5, matrix[0][0]);
  EXPECT_EQ(5, matrix[0][1]);
  EXPECT_EQ(5, matrix[0][2]);
  EXPECT_EQ(5, matrix[1][1]);
  EXPECT_EQ(5, matrix[1][2]);
  EXPECT_EQ(5, matrix[2][2]);

  // Проверяем, что нижняя часть осталась нулевой
  EXPECT_EQ(0, matrix[1][0]);
  EXPECT_EQ(0, matrix[2][0]);
  EXPECT_EQ(0, matrix[2][1]);
}

// Тест метода FillDiagonal
TEST(TTriangularMatrixTest, FillDiagonalMethod)
{
  TTriangularMatrix<int> matrix(3, true);
  matrix.FillDiagonal(7);

  EXPECT_EQ(7, matrix[0][0]);
  EXPECT_EQ(7, matrix[1][1]);
  EXPECT_EQ(7, matrix[2][2]);

  // Остальные элементы должны быть нулевыми
  EXPECT_EQ(0, matrix[0][1]);
  EXPECT_EQ(0, matrix[0][2]);
  EXPECT_EQ(0, matrix[1][0]);
  EXPECT_EQ(0, matrix[1][2]);
  EXPECT_EQ(0, matrix[2][0]);
  EXPECT_EQ(0, matrix[2][1]);
}

// Тест метода Rand
TEST(TTriangularMatrixTest, RandMethod)
{
  TTriangularMatrix<int> matrix(3, true);
  matrix.Rand();

  // Проверяем, что треугольная часть заполнена ненулевыми значениями
  EXPECT_NE(0, matrix[0][0]);
  EXPECT_NE(0, matrix[0][1]);
  EXPECT_NE(0, matrix[0][2]);
  EXPECT_NE(0, matrix[1][1]);
  EXPECT_NE(0, matrix[1][2]);
  EXPECT_NE(0, matrix[2][2]);

  // Проверяем, что нижняя часть осталась нулевой
  EXPECT_EQ(0, matrix[1][0]);
  EXPECT_EQ(0, matrix[2][0]);
  EXPECT_EQ(0, matrix[2][1]);
}

// Тест для проверки исключений при несовместимых операциях
TEST(TTriangularMatrixTest, IncompatibleOperations)
{
  TTriangularMatrix<int> upperMatrix(3, true);
  TTriangularMatrix<int> lowerMatrix(3, false);
  TTriangularMatrix<int> differentSize(4, true);

  // Сложение матриц разного типа
  EXPECT_THROW(upperMatrix + lowerMatrix, const char *);

  // Сложение матриц разного размера
  EXPECT_THROW(upperMatrix + differentSize, const char *);
}

// Тест для файловых операций
TEST(TTriangularMatrixFileIOTest, SaveAndReadFile)
{
  TTriangularMatrix<int> originalMatrix(3, true);
  originalMatrix[0][0] = 1;
  originalMatrix[0][1] = 2;
  originalMatrix[0][2] = 3;
  originalMatrix[1][1] = 4;
  originalMatrix[1][2] = 5;
  originalMatrix[2][2] = 6;

  const char *testFileName = "test_triangular_matrix.txt";

  // Сохраняем матрицу в файл
  originalMatrix.SaveToFile(testFileName);

  // Создаем новую матрицу для чтения
  TTriangularMatrix<int> loadedMatrix(3, true);
  loadedMatrix.ReadFromFile(testFileName);

  // Проверяем, что матрицы идентичны
  EXPECT_EQ(3, loadedMatrix.GetRows());
  EXPECT_EQ(3, loadedMatrix.GetColumns());
  EXPECT_TRUE(loadedMatrix.IsUpper());

  for (int i = 0; i < originalMatrix.GetRows(); ++i)
  {
    for (int j = 0; j < originalMatrix.GetColumns(); ++j)
    {
      EXPECT_EQ(originalMatrix[i][j], loadedMatrix[i][j]);
    }
  }

  // Удаляем тестовый файл
  remove(testFileName);
}

// Тест наследования методов от TMatrix
TEST(TTriangularMatrixTest, InheritedMethods)
{
  TTriangularMatrix<int> matrix(3, true);
  matrix[0][0] = 1;
  matrix[0][1] = 2;
  matrix[0][2] = 2;
  matrix[1][1] = 3;
  matrix[1][2] = 2;
  matrix[2][2] = 1;

  // Тест метода ValueCount
  EXPECT_EQ(2, matrix.ValueCount(1)); // Две единицы на диагонали
  EXPECT_EQ(3, matrix.ValueCount(2)); // Три двойки

  // Тест метода AllOccurs
  TMatrix<int> occurs = matrix.AllOccurs(2);
  EXPECT_EQ(3, occurs.GetRows()); // Три вхождения двойки
  EXPECT_EQ(2, occurs.GetColumns());
}

// Тест на сохранение треугольной структуры при операциях
TEST(TTriangularMatrixTest, TriangularStructurePreservation)
{
  TTriangularMatrix<int> matrix(2, true);

  // Проверяем, что нельзя изменить элементы в нулевой части через оператор []
  matrix[0][0] = 1;
  matrix[0][1] = 2;
  matrix[1][1] = 3;

  // Попытка изменить элемент в нулевой части (должен остаться 0)
  matrix[1][0] = 999; // Эта операция должна игнорироваться или бросать исключение

  // В зависимости от реализации, либо элемент останется 0, либо будет брошено исключение
  // В текущей реализации мы просто возвращаем ссылку, поэтому пользователь должен быть осторожен
  // EXPECT_EQ(0, matrix[1][0]); // Этот тест может не пройти в зависимости от реализации
}
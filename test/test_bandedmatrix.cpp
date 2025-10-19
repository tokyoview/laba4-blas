#include "gtest.h"
#include "TBandedMatrix.h"
#include <fstream>

// Тест конструктора по умолчанию
TEST(TBandedMatrixTest, DefaultConstructor) 
{
  TBandedMatrix<int> matrix;
  EXPECT_EQ(0, matrix.GetRows());
  EXPECT_EQ(0, matrix.GetColumns());
  EXPECT_EQ(0, matrix.GetBandwidth());
}

// Тест конструктора с параметрами
TEST(TBandedMatrixTest, ParametrizedConstructor) 
{
  TBandedMatrix<int> matrix(5, 2);
  EXPECT_EQ(5, matrix.GetRows());
  EXPECT_EQ(5, matrix.GetColumns()); // Квадратная матрица
  EXPECT_EQ(2, matrix.GetBandwidth());
  
  // Проверяем, что элементы внутри ленты инициализированы
  for (int i = 0; i < matrix.GetRows(); ++i) 
  {
    for (int j = 0; j < matrix.GetColumns(); ++j) 
    {
      if (matrix.IsInBand(i, j)) 
      {
        EXPECT_EQ(0, matrix[i][j]);
      }
    }
  }
}

// Тест метода IsInBand
TEST(TBandedMatrixTest, IsInBandMethod) 
{
  TBandedMatrix<int> matrix(5, 1); // bandwidth = 1
  EXPECT_TRUE(matrix.IsInBand(0, 0));
  EXPECT_TRUE(matrix.IsInBand(0, 1));
  EXPECT_TRUE(matrix.IsInBand(1, 0));
  EXPECT_TRUE(matrix.IsInBand(1, 1));
  EXPECT_TRUE(matrix.IsInBand(1, 2));
  EXPECT_TRUE(matrix.IsInBand(4, 3));
  EXPECT_TRUE(matrix.IsInBand(4, 4));
  
  EXPECT_FALSE(matrix.IsInBand(0, 2));  // Вне ленты
  EXPECT_FALSE(matrix.IsInBand(2, 0));  // Вне ленты
  EXPECT_FALSE(matrix.IsInBand(1, 3));  // Вне ленты
  EXPECT_FALSE(matrix.IsInBand(3, 1));  // Вне ленты
}

// Тест метода At с проверкой границ
TEST(TBandedMatrixTest, AtMethod) 
{
  TBandedMatrix<int> matrix(4, 1);
  matrix[0][0] = 1; matrix[0][1] = 2;
  matrix[1][0] = 3; matrix[1][1] = 4; matrix[1][2] = 5;
  
  EXPECT_EQ(1, matrix.At(0, 0));
  EXPECT_EQ(2, matrix.At(0, 1));
  EXPECT_EQ(5, matrix.At(1, 2));
  
  // Проверка исключения для элементов вне ленты
  EXPECT_THROW(matrix.At(0, 2), const char*);
  EXPECT_THROW(matrix.At(2, 0), const char*);
}

// Тест оператора сложения
TEST(TBandedMatrixTest, AdditionOperator) 
{
  TBandedMatrix<int> matrix1(3, 1);
  matrix1[0][0] = 1; matrix1[0][1] = 2;
  matrix1[1][0] = 3; matrix1[1][1] = 4; matrix1[1][2] = 5;
  matrix1[2][1] = 6; matrix1[2][2] = 7;
  
  TBandedMatrix<int> matrix2(3, 1);
  matrix2[0][0] = 8; matrix2[0][1] = 9;
  matrix2[1][0] = 1; matrix2[1][1] = 2; matrix2[1][2] = 3;
  matrix2[2][1] = 4; matrix2[2][2] = 5;
  
  TBandedMatrix<int> result = matrix1 + matrix2;
  
  EXPECT_EQ(9, result[0][0]);   // 1 + 8
  EXPECT_EQ(11, result[0][1]);  // 2 + 9
  EXPECT_EQ(4, result[1][0]);   // 3 + 1
  EXPECT_EQ(6, result[1][1]);   // 4 + 2
  EXPECT_EQ(8, result[1][2]);   // 5 + 3
  EXPECT_EQ(10, result[2][1]);  // 6 + 4
  EXPECT_EQ(12, result[2][2]);  // 7 + 5
  
  // Проверка на исключение при разных размерах
  TBandedMatrix<int> matrix3(4, 1);
  EXPECT_THROW(matrix1 + matrix3, const char*);
  
  // Проверка на исключение при разной ширине ленты
  TBandedMatrix<int> matrix4(3, 2);
  EXPECT_THROW(matrix1 + matrix4, const char*);
}

// Тест оператора вычитания
TEST(TBandedMatrixTest, SubtractionOperator) 
{
  TBandedMatrix<int> matrix1(3, 1);
  matrix1[0][0] = 10; matrix1[0][1] = 8;
  matrix1[1][0] = 7; matrix1[1][1] = 6; matrix1[1][2] = 5;
  matrix1[2][1] = 4; matrix1[2][2] = 3;
  
  TBandedMatrix<int> matrix2(3, 1);
  matrix2[0][0] = 1; matrix2[0][1] = 2;
  matrix2[1][0] = 3; matrix2[1][1] = 4; matrix2[1][2] = 5;
  matrix2[2][1] = 6; matrix2[2][2] = 7;
  
  TBandedMatrix<int> result = matrix1 - matrix2;
  
  EXPECT_EQ(9, result[0][0]);   // 10 - 1
  EXPECT_EQ(6, result[0][1]);   // 8 - 2
  EXPECT_EQ(4, result[1][0]);   // 7 - 3
  EXPECT_EQ(2, result[1][1]);   // 6 - 4
  EXPECT_EQ(0, result[1][2]);   // 5 - 5
  EXPECT_EQ(-2, result[2][1]);  // 4 - 6
  EXPECT_EQ(-4, result[2][2]);  // 3 - 7
}

// Тест оператора присваивания
TEST(TBandedMatrixTest, AssignmentOperator) 
{
  TBandedMatrix<int> matrix1(3, 1);
  matrix1[0][0] = 1; matrix1[0][1] = 2;
  matrix1[1][0] = 3; matrix1[1][1] = 4; matrix1[1][2] = 5;
  matrix1[2][1] = 6; matrix1[2][2] = 7;
  
  TBandedMatrix<int> matrix2(3, 1);
  matrix2 = matrix1;
  
  EXPECT_EQ(3, matrix2.GetRows());
  EXPECT_EQ(3, matrix2.GetColumns());
  EXPECT_EQ(1, matrix2.GetBandwidth());
  
  EXPECT_EQ(1, matrix2[0][0]);
  EXPECT_EQ(2, matrix2[0][1]);
  EXPECT_EQ(3, matrix2[1][0]);
  EXPECT_EQ(4, matrix2[1][1]);
  EXPECT_EQ(5, matrix2[1][2]);
  EXPECT_EQ(6, matrix2[2][1]);
  EXPECT_EQ(7, matrix2[2][2]);
}

// Тест оператора сравнения
TEST(TBandedMatrixTest, EqualityOperator) 
{
  TBandedMatrix<int> matrix1(3, 1);
  matrix1[0][0] = 1; matrix1[0][1] = 2;
  matrix1[1][0] = 3; matrix1[1][1] = 4; matrix1[1][2] = 5;
  matrix1[2][1] = 6; matrix1[2][2] = 7;
  
  TBandedMatrix<int> matrix2(3, 1);
  matrix2[0][0] = 1; matrix2[0][1] = 2;
  matrix2[1][0] = 3; matrix2[1][1] = 4; matrix2[1][2] = 5;
  matrix2[2][1] = 6; matrix2[2][2] = 7;
  
  EXPECT_TRUE(matrix1 == matrix2);
  
  matrix2[1][1] = 8; // Изменяем один элемент
  EXPECT_FALSE(matrix1 == matrix2);
  
  // Матрицы с разной шириной ленты не равны
  TBandedMatrix<int> matrix3(3, 2);
  EXPECT_FALSE(matrix1 == matrix3);
}

// Тест метода ToDenseMatrix
TEST(TBandedMatrixTest, ToDenseMatrixMethod) 
{
  TBandedMatrix<int> bandedMatrix(3, 1);
  bandedMatrix[0][0] = 1; bandedMatrix[0][1] = 2;
  bandedMatrix[1][0] = 3; bandedMatrix[1][1] = 4; bandedMatrix[1][2] = 5;
  bandedMatrix[2][1] = 6; bandedMatrix[2][2] = 7;
  
  TMatrix<int> denseMatrix = bandedMatrix.ToDenseMatrix();
  
  EXPECT_EQ(3, denseMatrix.GetRows());
  EXPECT_EQ(3, denseMatrix.GetColumns());
  
  // Проверяем все элементы
  EXPECT_EQ(1, denseMatrix[0][0]);
  EXPECT_EQ(2, denseMatrix[0][1]);
  EXPECT_EQ(0, denseMatrix[0][2]); // Вне ленты
  
  EXPECT_EQ(3, denseMatrix[1][0]);
  EXPECT_EQ(4, denseMatrix[1][1]);
  EXPECT_EQ(5, denseMatrix[1][2]);
  
  EXPECT_EQ(0, denseMatrix[2][0]); // Вне ленты
  EXPECT_EQ(6, denseMatrix[2][1]);
  EXPECT_EQ(7, denseMatrix[2][2]);
}

// Тест метода Rand
TEST(TBandedMatrixTest, RandMethod) 
{
  TBandedMatrix<int> matrix(4, 1);
  matrix.Rand();
  
  // Проверяем, что только элементы внутри ленты заполнены
  for (int i = 0; i < matrix.GetRows(); ++i) 
  {
    for (int j = 0; j < matrix.GetColumns(); ++j) 
    {
      if (matrix.IsInBand(i, j)) 
      {
        EXPECT_NE(0, matrix[i][j]); // Большинство значений не нулевые
      }
    }
  }
}

// Тест для SaveToFile и ReadFromFile
TEST(TBandedMatrixFileIOTest, SaveAndReadFile) 
{
  TBandedMatrix<int> originalMatrix(3, 1);
  originalMatrix[0][0] = 1; originalMatrix[0][1] = 2;
  originalMatrix[1][0] = 3; originalMatrix[1][1] = 4; originalMatrix[1][2] = 5;
  originalMatrix[2][1] = 6; originalMatrix[2][2] = 7;

  const char* testFileName = "test_banded_matrix.txt";

  // Сохраняем матрицу в файл
  originalMatrix.SaveToFile(testFileName);

  // Проверяем, что файл создан
  std::ifstream testFile(testFileName);
  EXPECT_TRUE(testFile.is_open());
  testFile.close();

  // Создаем новую матрицу для чтения
  TBandedMatrix<int> loadedMatrix(3, 1);
  loadedMatrix.ReadFromFile(testFileName);

  // Проверяем, что матрицы идентичны
  EXPECT_EQ(3, loadedMatrix.GetRows());
  EXPECT_EQ(3, loadedMatrix.GetColumns());
  EXPECT_EQ(1, loadedMatrix.GetBandwidth());
  
  for (int i = 0; i < originalMatrix.GetRows(); ++i) 
  {
    for (int j = 0; j < originalMatrix.GetColumns(); ++j) 
    {
      if (originalMatrix.IsInBand(i, j)) 
      {
        EXPECT_EQ(originalMatrix[i][j], loadedMatrix[i][j]);
      }
    }
  }

  // Удаляем тестовый файл
  remove(testFileName);
}

// Тест для проверки исключения при несовпадении размеров при чтении из файла
TEST(TBandedMatrixFileIOTest, ReadWithWrongSize) 
{
  TBandedMatrix<int> originalMatrix(3, 1);
  originalMatrix[0][0] = 1; originalMatrix[0][1] = 2;
  originalMatrix[1][0] = 3; originalMatrix[1][1] = 4; originalMatrix[1][2] = 5;

  const char* testFileName = "test_banded_matrix.txt";

  // Сохраняем матрицу в файл
  originalMatrix.SaveToFile(testFileName);

  // Пытаемся прочитать в матрицу другого размера
  TBandedMatrix<int> wrongSizeMatrix(4, 1);
  EXPECT_THROW(wrongSizeMatrix.ReadFromFile(testFileName), const char*);

  // Пытаемся прочитать в матрицу с другой шириной ленты
  TBandedMatrix<int> wrongBandMatrix(3, 2);
  EXPECT_THROW(wrongBandMatrix.ReadFromFile(testFileName), const char*);

  // Удаляем тестовый файл
  remove(testFileName);
}

// Тест для пустой матрицы
TEST(TBandedMatrixFileIOTest, EmptyMatrix) 
{
  TBandedMatrix<int> emptyMatrix;
  const char* testFileName = "empty_banded_matrix.txt";

  // Сохраняем пустую матрицу
  emptyMatrix.SaveToFile(testFileName);

  // Проверяем содержимое файла
  std::ifstream testFile(testFileName);
  int rows, bandwidth;
  testFile >> rows >> bandwidth;
  EXPECT_EQ(0, rows);
  EXPECT_EQ(0, bandwidth);
  testFile.close();

  // Пытаемся прочитать
  TBandedMatrix<int> loadedMatrix;
  loadedMatrix.ReadFromFile(testFileName);
  EXPECT_EQ(0, loadedMatrix.GetRows());
  EXPECT_EQ(0, loadedMatrix.GetColumns());
  EXPECT_EQ(0, loadedMatrix.GetBandwidth());

  // Удаляем тестовый файл
  remove(testFileName);
}

// Тест для проверки обработки несуществующего файла
TEST(TBandedMatrixFileIOTest, NonExistentFile) 
{
  TBandedMatrix<int> matrix(2, 1);
  const char* nonExistentFile = "non_existent_banded_file.txt";
  
  EXPECT_THROW(matrix.ReadFromFile(nonExistentFile), const char*);
}

// Тест метода SetBandwidth
TEST(TBandedMatrixTest, SetBandwidthMethod) 
{
  TBandedMatrix<int> matrix(5, 1);
  EXPECT_EQ(1, matrix.GetBandwidth());
  
  matrix.SetBandwidth(2);
  EXPECT_EQ(2, matrix.GetBandwidth());
  
  // Проверка на недопустимую ширину ленты
  EXPECT_THROW(matrix.SetBandwidth(-1), const char*);
  EXPECT_THROW(matrix.SetBandwidth(5), const char*); // Больше размера матрицы
}

// Тест производительности - сравнение с плотной матрицей
TEST(TBandedMatrixPerformanceTest, CompareWithDenseMatrix) 
{
  const int SIZE = 100;
  const int BANDWIDTH = 5;
  
  TBandedMatrix<int> bandedMatrix(SIZE, BANDWIDTH);
  TMatrix<int> denseMatrix(SIZE, SIZE);
  
  // Заполняем обе матрицы одинаковыми значениями в пределах ленты
  for (int i = 0; i < SIZE; ++i) 
  {
    for (int j = std::max(0, i - BANDWIDTH); j <= std::min(SIZE - 1, i + BANDWIDTH); ++j) 
    {
      int value = i + j;
      bandedMatrix[i][j] = value;
      denseMatrix[i][j] = value;
    }
  }
  
  // Создаем тестовый вектор
  TVector<int> testVector(SIZE);
  for (int i = 0; i < SIZE; ++i) 
  {
    testVector[i] = i;
  }
  
  // Умножение должно дать одинаковый результат
  TVector<int> bandedResult = bandedMatrix.MultiplyByVector(testVector);
  TVector<int> denseResult(SIZE);
  
  // Умножение плотной матрицы на вектор
  for (int i = 0; i < SIZE; ++i) 
  {
    denseResult[i] = 0;
    for (int j = 0; j < SIZE; ++j) 
    {
      denseResult[i] += denseMatrix[i][j] * testVector[j];
    }
  }
  
  // Результаты должны совпадать
  for (int i = 0; i < SIZE; ++i) 
  {
    EXPECT_EQ(denseResult[i], bandedResult[i]);
  }
}
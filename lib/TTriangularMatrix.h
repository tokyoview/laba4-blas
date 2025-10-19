#pragma once
#include "TMatrix.h"

template <class T>
class TTriangularMatrix : public TMatrix<T>
{
private:
  bool isUpper; // true - верхняя треугольная, false - нижняя треугольная

public:
  TTriangularMatrix();
  TTriangularMatrix(int size, bool upper = true);
  TTriangularMatrix(const TTriangularMatrix<T> &m);
  TTriangularMatrix(TTriangularMatrix<T> &&m);
  virtual ~TTriangularMatrix();

  bool IsUpper() const;
  void SetTriangularType(bool upper);

  // Переопределение операторов для сохранения треугольной структуры
  virtual TTriangularMatrix<T> operator+(const TTriangularMatrix<T> &m);
  virtual TTriangularMatrix<T> operator-(const TTriangularMatrix<T> &m);
  virtual TTriangularMatrix<T> operator*(const TTriangularMatrix<T> &m);

  virtual TTriangularMatrix<T> &operator=(const TTriangularMatrix<T> &obj);
  virtual TTriangularMatrix<T> &operator=(TTriangularMatrix<T> &&obj);

  // Запрещаем изменение элементов, нарушающих треугольную структуру
  virtual TVector<T> &operator[](int index) override;
  virtual const TVector<T> &operator[](int index) const override;

  // Специализированные методы для треугольных матриц
  virtual T Determinant() const;
  virtual TTriangularMatrix<T> Transpose() const;
  virtual void MakeIdentity();

  // Заполнение матрицы
  virtual void Rand() override;
  virtual void FillTriangle(const T &value);
  virtual void FillDiagonal(const T &value);
};

template <class T>
inline TTriangularMatrix<T>::TTriangularMatrix()
    : TMatrix<T>(), isUpper(true)
{
}

template <class T>
inline TTriangularMatrix<T>::TTriangularMatrix(int size, bool upper)
    : TMatrix<T>(size, size), isUpper(upper)
{
}

template <class T>
inline TTriangularMatrix<T>::TTriangularMatrix(const TTriangularMatrix<T> &m)
    : TMatrix<T>(m), isUpper(m.isUpper)
{
}

template <class T>
inline TTriangularMatrix<T>::TTriangularMatrix(TTriangularMatrix<T> &&m)
    : TMatrix<T>(std::move(m)), isUpper(m.isUpper)
{
}

template <class T>
inline TTriangularMatrix<T>::~TTriangularMatrix()
{
}

template <class T>
inline bool TTriangularMatrix<T>::IsUpper() const
{
  return isUpper;
}

template <class T>
inline void TTriangularMatrix<T>::SetTriangularType(bool upper)
{
  isUpper = upper;
}

template <class T>
inline TTriangularMatrix<T> TTriangularMatrix<T>::operator+(const TTriangularMatrix<T> &m)
{
  if (this->GetRows() != m.GetRows() || isUpper != m.isUpper)
    throw "Incompatible matrices for addition";

  TTriangularMatrix<T> result(this->GetRows(), isUpper);
  for (int i = 0; i < this->GetRows(); ++i)
  {
    for (int j = 0; j < this->GetColumns(); ++j)
    {
      // Сохраняем треугольную структуру
      if ((isUpper && i <= j) || (!isUpper && i >= j))
      {
        result[i][j] = (*this)[i][j] + m[i][j];
      }
      else
      {
        result[i][j] = T(0); // Нули в ненужной части
      }
    }
  }
  return result;
}

template <class T>
inline TTriangularMatrix<T> TTriangularMatrix<T>::operator-(const TTriangularMatrix<T> &m)
{
  if (this->GetRows() != m.GetRows() || isUpper != m.isUpper)
    throw "Incompatible matrices for subtraction";

  TTriangularMatrix<T> result(this->GetRows(), isUpper);
  for (int i = 0; i < this->GetRows(); ++i)
  {
    for (int j = 0; j < this->GetColumns(); ++j)
    {
      if ((isUpper && i <= j) || (!isUpper && i >= j))
      {
        result[i][j] = (*this)[i][j] - m[i][j];
      }
      else
      {
        result[i][j] = T(0);
      }
    }
  }
  return result;
}

template <class T>
inline TTriangularMatrix<T> TTriangularMatrix<T>::operator*(const TTriangularMatrix<T> &m)
{
  if (this->GetRows() != m.GetRows() || isUpper != m.isUpper)
    throw "Incompatible matrices for multiplication";

  TTriangularMatrix<T> result(this->GetRows(), isUpper);
  for (int i = 0; i < this->GetRows(); ++i)
  {
    for (int j = 0; j < this->GetColumns(); ++j)
    {
      if ((isUpper && i <= j) || (!isUpper && i >= j))
      {
        result[i][j] = T(0);
        for (int k = 0; k < this->GetRows(); ++k)
        {
          // Учитываем треугольную структуру при умножении
          if ((isUpper && i <= k && k <= j) || (!isUpper && i >= k && k >= j))
          {
            result[i][j] += (*this)[i][k] * m[k][j];
          }
        }
      }
      else
      {
        result[i][j] = T(0);
      }
    }
  }
  return result;
}


template <class T>
inline TTriangularMatrix<T> &TTriangularMatrix<T>::operator=(const TTriangularMatrix<T> &obj)
{
  if (this != &obj)
  {
    TMatrix<T>::operator=(obj);
    isUpper = obj.isUpper;
  }
  return *this;
}

template <class T>
inline TTriangularMatrix<T> &TTriangularMatrix<T>::operator=(TTriangularMatrix<T> &&obj)
{
  if (this != &obj)
  {
    TMatrix<T>::operator=(std::move(obj));
    isUpper = obj.isUpper;
  }
  return *this;
}

template <class T>
inline TVector<T> &TTriangularMatrix<T>::operator[](int index)
{
  // Возвращаем доступ к строке, но пользователь должен быть осторожен
  // при изменении элементов, чтобы не нарушить треугольную структуру
  return TMatrix<T>::operator[](index);
}

template <class T>
inline const TVector<T> &TTriangularMatrix<T>::operator[](int index) const
{
  return TMatrix<T>::operator[](index);
}

template <class T>
inline T TTriangularMatrix<T>::Determinant() const
{
  // Для треугольной матрицы определитель равен произведению диагональных элементов
  T det = T(1);
  for (int i = 0; i < this->GetRows(); ++i)
  {
    det *= (*this)[i][i];
  }
  return det;
}

template <class T>
inline TTriangularMatrix<T> TTriangularMatrix<T>::Transpose() const
{
  // Транспонирование меняет тип треугольной матрицы
  TTriangularMatrix<T> result(this->GetRows(), !isUpper);
  for (int i = 0; i < this->GetRows(); ++i)
  {
    for (int j = 0; j < this->GetColumns(); ++j)
    {
      result[j][i] = (*this)[i][j];
    }
  }
  return result;
}

template <class T>
inline void TTriangularMatrix<T>::MakeIdentity()
{
  for (int i = 0; i < this->GetRows(); ++i)
  {
    for (int j = 0; j < this->GetColumns(); ++j)
    {
      if (i == j)
      {
        (*this)[i][j] = T(1);
      }
      else if ((isUpper && i < j) || (!isUpper && i > j))
      {
        (*this)[i][j] = T(0);
      }
      // В другой треугольной части оставляем нули
    }
  }
}

template <class T>
inline void TTriangularMatrix<T>::Rand()
{
  for (int i = 0; i < this->GetRows(); ++i)
  {
    for (int j = 0; j < this->GetColumns(); ++j)
    {
      if ((isUpper && i <= j) || (!isUpper && i >= j))
      {
        (*this)[i][j] = std::rand() % 10; // Случайные числа от 0 до 9
      }
      else
      {
        (*this)[i][j] = T(0);
      }
    }
  }
}

template <class T>
inline void TTriangularMatrix<T>::FillTriangle(const T &value)
{
  for (int i = 0; i < this->GetRows(); ++i)
  {
    for (int j = 0; j < this->GetColumns(); ++j)
    {
      if ((isUpper && i <= j) || (!isUpper && i >= j))
      {
        (*this)[i][j] = value;
      }
      else
      {
        (*this)[i][j] = T(0);
      }
    }
  }
}

template <class T>
inline void TTriangularMatrix<T>::FillDiagonal(const T &value)
{
  for (int i = 0; i < this->GetRows(); ++i)
  {
    (*this)[i][i] = value;
  }
}
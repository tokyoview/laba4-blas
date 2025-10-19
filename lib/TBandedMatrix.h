#pragma once
#include "TMatrix.h"

template <class T>
class TBandedMatrix : public TMatrix<T>
{
private:
  int bandwidth; // полуширина ленты (общее количество диагоналей = 2*bandwidth + 1)

public:
  TBandedMatrix();
  TBandedMatrix(int size, int bandwidth);
  TBandedMatrix(const TBandedMatrix<T> &m);
  TBandedMatrix(TBandedMatrix<T> &&m);
  virtual ~TBandedMatrix();

  int GetBandwidth() const;
  void SetBandwidth(int newBandwidth);

  // Проверка, находится ли элемент внутри ленты
  bool IsInBand(int i, int j) const;

  // Переопределенные операторы с учетом ленточной структуры
  virtual TBandedMatrix<T> operator+(const TBandedMatrix<T> &m);
  virtual TBandedMatrix<T> operator-(const TBandedMatrix<T> &m);
  virtual TBandedMatrix<T> operator*(const TBandedMatrix<T> &m);

  virtual TBandedMatrix<T> &operator=(const TBandedMatrix<T> &obj);
  virtual TBandedMatrix<T> &operator=(TBandedMatrix<T> &&obj);
  virtual bool operator==(const TBandedMatrix<T> &obj);

  // Доступ к элементам с проверкой на принадлежность ленте
  virtual T &At(int i, int j);
  virtual const T &At(int i, int j) const;

  // Переопределение оператора [] для работы с ленточной структурой
  virtual TVector<T> &operator[](int index) override;
  virtual const TVector<T> &operator[](int index) const override;

  // Эффективное умножение на вектор
  virtual TVector<T> MultiplyByVector(const TVector<T> &vec) const;

  // Заполнение матрицы случайными значениями только в пределах ленты
  virtual void Rand() override;

  // Сохранение и загрузка с учетом ленточной структуры
  virtual void SaveToFile(const char *dest = "./banded_data.txt") override;
  virtual void ReadFromFile(const char *dest = "./banded_data.txt") override;

  // Преобразование в плотную матрицу (для отладки)
  TMatrix<T> ToDenseMatrix() const;

private:
  void InitializeMatrix();
};

template <class T>
inline TBandedMatrix<T>::TBandedMatrix() : TMatrix<T>(), bandwidth(0)
{
}

template <class T>
inline TBandedMatrix<T>::TBandedMatrix(int size, int bandwidth)
    : TMatrix<T>(size, size), bandwidth(bandwidth)
{
  if (bandwidth < 0 || bandwidth >= size)
    throw "Invalid bandwidth";
  InitializeMatrix();
}

template <class T>
inline TBandedMatrix<T>::TBandedMatrix(const TBandedMatrix<T> &m)
    : TMatrix<T>(m), bandwidth(m.bandwidth)
{
}

template <class T>
inline TBandedMatrix<T>::TBandedMatrix(TBandedMatrix<T> &&m)
    : TMatrix<T>(std::move(m)), bandwidth(m.bandwidth)
{
}

template <class T>
inline TBandedMatrix<T>::~TBandedMatrix()
{
}

template <class T>
inline int TBandedMatrix<T>::GetBandwidth() const
{
  return bandwidth;
}

template <class T>
inline void TBandedMatrix<T>::SetBandwidth(int newBandwidth)
{
  if (newBandwidth < 0 || newBandwidth >= this->GetRows())
    throw "Invalid bandwidth";
  bandwidth = newBandwidth;
  InitializeMatrix();
}

template <class T>
inline bool TBandedMatrix<T>::IsInBand(int i, int j) const
{
  return std::abs(i - j) <= bandwidth;
}

template <class T>
inline TBandedMatrix<T> TBandedMatrix<T>::operator+(const TBandedMatrix<T> &m)
{
  if (this->GetRows() != m.GetRows() || bandwidth != m.bandwidth)
    throw "Matrix dimensions or bandwidth don't match";

  TBandedMatrix<T> res(this->GetRows(), bandwidth);
  for (int i = 0; i < this->GetRows(); ++i)
  {
    for (int j = std::max(0, i - bandwidth); j <= std::min(this->GetColumns() - 1, i + bandwidth); ++j)
    {
      if (IsInBand(i, j))
        res[i][j] = (*this)[i][j] + m[i][j];
    }
  }
  return res;
}

template <class T>
inline TBandedMatrix<T> TBandedMatrix<T>::operator-(const TBandedMatrix<T> &m)
{
  if (this->GetRows() != m.GetRows() || bandwidth != m.bandwidth)
    throw "Matrix dimensions or bandwidth don't match";

  TBandedMatrix<T> res(this->GetRows(), bandwidth);
  for (int i = 0; i < this->GetRows(); ++i)
  {
    for (int j = std::max(0, i - bandwidth); j <= std::min(this->GetColumns() - 1, i + bandwidth); ++j)
    {
      if (IsInBand(i, j))
        res[i][j] = (*this)[i][j] - m[i][j];
    }
  }
  return res;
}

template <class T>
inline TBandedMatrix<T> TBandedMatrix<T>::operator*(const TBandedMatrix<T> &m)
{
  if (this->GetColumns() != m.GetRows())
    throw "Matrix dimensions don't match for multiplication";

  int newBandwidth = std::min(bandwidth + m.bandwidth, this->GetRows() - 1);
  TBandedMatrix<T> res(this->GetRows(), newBandwidth);

  for (int i = 0; i < this->GetRows(); ++i)
  {
    for (int j = std::max(0, i - newBandwidth); j <= std::min(this->GetRows() - 1, i + newBandwidth); ++j)
    {
      T sum = T();
      int start = std::max(std::max(0, i - bandwidth), j - m.bandwidth);
      int end = std::min(std::min(this->GetColumns() - 1, i + bandwidth), j + m.bandwidth);

      for (int k = start; k <= end; ++k)
      {
        if (IsInBand(i, k) && m.IsInBand(k, j))
          sum += (*this)[i][k] * m[k][j];
      }
      res[i][j] = sum;
    }
  }
  return res;
}

template <class T>
inline T &TBandedMatrix<T>::At(int i, int j)
{
  if (!IsInBand(i, j))
    throw "Element outside matrix band";
  return (*this)[i][j];
}

template <class T>
inline const T &TBandedMatrix<T>::At(int i, int j) const
{
  if (!IsInBand(i, j))
    throw "Element outside matrix band";
  return (*this)[i][j];
}

template <class T>
inline TVector<T> &TBandedMatrix<T>::operator[](int index)
{
  return TMatrix<T>::operator[](index);
}

template <class T>
inline const TVector<T> &TBandedMatrix<T>::operator[](int index) const
{
  return TMatrix<T>::operator[](index);
}

template <class T>
inline TVector<T> TBandedMatrix<T>::MultiplyByVector(const TVector<T> &vec) const
{
  if (this->GetColumns() != vec.GetSize())
    throw "Matrix and vector dimensions don't match";

  TVector<T> res(this->GetRows());
  for (int i = 0; i < this->GetRows(); ++i)
  {
    T sum = T();
    int start = std::max(0, i - bandwidth);
    int end = std::min(this->GetColumns() - 1, i + bandwidth);

    for (int j = start; j <= end; ++j)
    {
      if (IsInBand(i, j))
        sum += (*this)[i][j] * vec[j];
    }
    res[i] = sum;
  }
  return res;
}

template <class T>
inline void TBandedMatrix<T>::Rand()
{
  for (int i = 0; i < this->GetRows(); ++i)
  {
    for (int j = std::max(0, i - bandwidth); j <= std::min(this->GetColumns() - 1, i + bandwidth); ++j)
    {
      if (IsInBand(i, j))
        (*this)[i][j] = std::rand() % 100; // случайные значения от 0 до 99
    }
  }
}

template <class T>
inline void TBandedMatrix<T>::SaveToFile(const char *dest)
{
  std::ofstream file(dest);
  if (!file.is_open())
    throw "Cannot open file for writing";

  file << this->GetRows() << "\n";
  file << bandwidth << "\n";

  for (int i = 0; i < this->GetRows(); ++i)
  {
    for (int j = std::max(0, i - bandwidth); j <= std::min(this->GetColumns() - 1, i + bandwidth); ++j)
    {
      if (IsInBand(i, j))
        file << i << " " << j << " " << (*this)[i][j] << "\n";
    }
  }
  file.close();
}

template <class T>
inline void TBandedMatrix<T>::ReadFromFile(const char *dest)
{
  std::ifstream file(dest);
  if (!file.is_open())
    throw "Cannot open file for reading";

  int size, fileBandwidth;
  file >> size >> fileBandwidth;

  if (size != this->GetRows() || fileBandwidth != bandwidth)
    throw "Matrix dimensions or bandwidth don't match file data";

  // Очищаем матрицу
  InitializeMatrix();

  int i, j;
  T value;
  while (file >> i >> j >> value)
  {
    if (IsInBand(i, j))
      (*this)[i][j] = value;
  }
  file.close();
}

template <class T>
inline TMatrix<T> TBandedMatrix<T>::ToDenseMatrix() const
{
  TMatrix<T> dense(this->GetRows(), this->GetColumns());
  for (int i = 0; i < this->GetRows(); ++i)
  {
    for (int j = 0; j < this->GetColumns(); ++j)
    {
      if (IsInBand(i, j))
        dense[i][j] = (*this)[i][j];
      else
        dense[i][j] = T(); // нулевое значение
    }
  }
  return dense;
}

template <class T>
inline TBandedMatrix<T> &TBandedMatrix<T>::operator=(const TBandedMatrix<T> &obj)
{
  if (this != &obj)
  {
    TMatrix<T>::operator=(obj);
    bandwidth = obj.bandwidth;
  }
  return *this;
}

template <class T>
inline TBandedMatrix<T> &TBandedMatrix<T>::operator=(TBandedMatrix<T> &&obj)
{
  if (this != &obj)
  {
    TMatrix<T>::operator=(std::move(obj));
    bandwidth = obj.bandwidth;
  }
  return *this;
}

template <class T>
inline bool TBandedMatrix<T>::operator==(const TBandedMatrix<T> &obj)
{
  if (this->GetRows() != obj.GetRows() || bandwidth != obj.bandwidth)
    return false;

  for (int i = 0; i < this->GetRows(); ++i)
  {
    for (int j = std::max(0, i - bandwidth); j <= std::min(this->GetColumns() - 1, i + bandwidth); ++j)
    {
      if (IsInBand(i, j) && (*this)[i][j] != obj[i][j])
        return false;
    }
  }
  return true;
}

template <class T>
inline void TBandedMatrix<T>::InitializeMatrix()
{
  // Инициализируем только элементы внутри ленты
  for (int i = 0; i < this->GetRows(); ++i)
  {
    for (int j = 0; j < this->GetColumns(); ++j)
    {
      if (IsInBand(i, j))
        (*this)[i][j] = T(); // значение по умолчанию
      else
        (*this)[i][j] = T(); // можно установить в 0 для ясности
    }
  }
}
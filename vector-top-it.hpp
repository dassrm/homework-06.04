#ifndef VECTOR_TOP_IT_HPP
#define VECTOR_TOP_IT_HPP
#include <cstddef>
#include <stdexcept>
#include <utility>

namespace topit {
  template< class T >
  struct Vector {
    Vector();
    Vector(size_t s, const T& val);
    ~Vector();

    Vector(const Vector< T >&);
    Vector< T >& operator=(const Vector< T >&);
    Vector(Vector< T >&&) noexcept;
    Vector< T >& operator=(Vector< T >&&) noexcept;

    void swap(Vector< T >&) noexcept;
    bool isEmpty() const noexcept;
    size_t getSize() const noexcept;
    size_t getCapacity() const noexcept;

    void pushBack(const T& val);
    void pushFront(const T& val);

    void insert(size_t pos, const T& val);
    void insert(size_t pos, const Vector< T >& rhs, size_t b, size_t e);
    void erase(size_t pos);

    struct VectorIterator {
      using iterator_category = std::random_access_iterator_tag;
      using value_type        = T;
      using difference_type   = std::ptrdiff_t;
      using pointer           = T*;
      using reference         = T&;

      explicit VectorIterator(T* ptr) noexcept:
        ptr_(ptr)
      {}

      T& operator*() const noexcept { return *ptr_; }
      T* operator->() const noexcept { return ptr_; }

      VectorIterator& operator++() noexcept { ++ptr_; return *this; }
      VectorIterator  operator++(int) noexcept { VectorIterator tmp(*this); ++ptr_; return tmp; }
      VectorIterator& operator--() noexcept { --ptr_; return *this; }
      VectorIterator  operator--(int) noexcept { VectorIterator tmp(*this); --ptr_; return tmp; }

      VectorIterator operator+(std::ptrdiff_t n) const noexcept { return VectorIterator(ptr_ + n); }
      VectorIterator operator-(std::ptrdiff_t n) const noexcept { return VectorIterator(ptr_ - n); }
      std::ptrdiff_t operator-(const VectorIterator& rhs) const noexcept { return ptr_ - rhs.ptr_; }

      bool operator==(const VectorIterator& rhs) const noexcept { return ptr_ == rhs.ptr_; }
      bool operator!=(const VectorIterator& rhs) const noexcept { return ptr_ != rhs.ptr_; }
      bool operator< (const VectorIterator& rhs) const noexcept { return ptr_ <  rhs.ptr_; }
      bool operator> (const VectorIterator& rhs) const noexcept { return ptr_ >  rhs.ptr_; }
      bool operator<=(const VectorIterator& rhs) const noexcept { return ptr_ <= rhs.ptr_; }
      bool operator>=(const VectorIterator& rhs) const noexcept { return ptr_ >= rhs.ptr_; }

      T* ptr_;
    };

    VectorIterator begin() noexcept { return VectorIterator(data_); }
    VectorIterator end()   noexcept { return VectorIterator(data_ + size_); }

    void insert(VectorIterator pos, const T& val);
    void erase(VectorIterator pos);
    template< class IT >
    void insert(VectorIterator pos, IT begin, IT end);

    T& operator[](size_t id) noexcept;
    const T& operator[](size_t id) const noexcept;
    T& at(size_t id);
    const T& at(size_t id) const;

   private:
    T* data_;
    size_t size_, capacity_;

    explicit Vector(size_t s);
  };

  template< class T >
  bool operator==(const Vector< T >& lhs, const Vector< T >& rhs) {
    if (lhs.getSize() != rhs.getSize()) {
      return false;
    }
    for (size_t i = 0; i < lhs.getSize(); ++i) {
      if (lhs[i] != rhs[i]) {
        return false;
      }
    }
    return true;
  }

  template< class T >
  bool operator!=(const Vector< T >& lhs, const Vector< T >& rhs) {
    return !(lhs == rhs);
  }
}

template< class T >
topit::Vector< T >::Vector():
  data_(nullptr),
  size_(0),
  capacity_(0)
{}

template< class T >
topit::Vector< T >::Vector(size_t size):
  data_(size ? new T[size] : nullptr),
  size_(size),
  capacity_(size)
{}

template< class T >
topit::Vector< T >::Vector(size_t size, const T& val):
  Vector(size)
{
  for (size_t i = 0; i < size; ++i) {
    data_[i] = val;
  }
}

template< class T >
topit::Vector< T >::~Vector()
{
  delete[] data_;
}

template< class T >
topit::Vector< T >::Vector(const Vector< T >& rhs):
  Vector(rhs.getSize())
{
  for (size_t i = 0; i < getSize(); ++i) {
    data_[i] = rhs.data_[i];
  }
}

template< class T >
topit::Vector< T >& topit::Vector< T >::operator=(const Vector< T >& rhs)
{
  if (this == std::addressof(rhs)) {
    return *this;
  }
  Vector< T > cpy(rhs);
  swap(cpy);
  return *this;
}

template< class T >
topit::Vector< T >::Vector(Vector< T >&& rhs) noexcept:
  data_(rhs.data_),
  size_(rhs.size_),
  capacity_(rhs.capacity_)
{
  rhs.data_ = nullptr;
  rhs.size_ = 0;
  rhs.capacity_ = 0;
}

template< class T >
topit::Vector< T >& topit::Vector< T >::operator=(Vector< T >&& rhs) noexcept
{
  Vector< T > cpy(std::move(rhs));
  swap(cpy);
  return *this;
}

template< class T >
void topit::Vector< T >::swap(Vector< T >& rhs) noexcept
{
  std::swap(data_, rhs.data_);
  std::swap(size_, rhs.size_);
  std::swap(capacity_, rhs.capacity_);
}

template< class T >
bool topit::Vector< T >::isEmpty() const noexcept
{
  return !size_;
}

template< class T >
size_t topit::Vector< T >::getSize() const noexcept
{
  return size_;
}

template< class T >
size_t topit::Vector< T >::getCapacity() const noexcept
{
  return capacity_;
}

template< class T >
T& topit::Vector< T >::operator[](size_t id) noexcept
{
  return data_[id];
}

template< class T >
const T& topit::Vector< T >::operator[](size_t id) const noexcept
{
  return data_[id];
}

template< class T >
T& topit::Vector< T >::at(size_t id)
{
  return const_cast< T& >(static_cast< const Vector< T >* >(this)->at(id));
}

template< class T >
const T& topit::Vector< T >::at(size_t id) const
{
  if (id < getSize()) {
    return data_[id];
  }
  throw std::out_of_range("bad id");
}

template< class T >
void topit::Vector< T >::pushBack(const T& val)
{
  Vector< T > result(getSize() + 1);
  for (size_t i = 0; i < getSize(); ++i) {
    result[i] = (*this)[i];
  }
  result[getSize()] = val;
  swap(result);
}

template< class T >
void topit::Vector< T >::pushFront(const T& val)
{
  Vector< T > result(getSize() + 1);
  result[0] = val;
  for (size_t i = 0; i < getSize(); ++i) {
    result[i + 1] = (*this)[i];
  }
  swap(result);
}

template< class T >
void topit::Vector< T >::insert(size_t pos, const T& val)
{
  if (pos > getSize()) {
    throw std::out_of_range("insert: pos out of range");
  }
  Vector< T > result(getSize() + 1);
  for (size_t i = 0; i < pos; ++i) {
    result[i] = (*this)[i];
  }
  result[pos] = val;
  for (size_t i = pos; i < getSize(); ++i) {
    result[i + 1] = (*this)[i];
  }
  swap(result);
}

template< class T >
void topit::Vector< T >::insert(size_t pos, const Vector< T >& rhs, size_t b, size_t e)
{
  if (pos > getSize() || b > e || e > rhs.getSize()) {
    throw std::out_of_range("insert: range out of bounds");
  }
  size_t count = e - b;
  Vector< T > result(getSize() + count);
  for (size_t i = 0; i < pos; ++i) {
    result[i] = (*this)[i];
  }
  for (size_t i = 0; i < count; ++i) {
    result[pos + i] = rhs[b + i];
  }
  for (size_t i = pos; i < getSize(); ++i) {
    result[count + i] = (*this)[i];
  }
  swap(result);
}

template< class T >
void topit::Vector< T >::erase(size_t pos)
{
  if (pos >= getSize()) {
    throw std::out_of_range("erase: pos out of range");
  }
  Vector< T > result(getSize() - 1);
  for (size_t i = 0; i < pos; ++i) {
    result[i] = (*this)[i];
  }
  for (size_t i = pos + 1; i < getSize(); ++i) {
    result[i - 1] = (*this)[i];
  }
  swap(result);
}

template< class T >
void topit::Vector< T >::insert(VectorIterator pos, const T& val)
{
  size_t idx = static_cast< size_t >(pos - begin());
  insert(idx, val);
}

template< class T >
void topit::Vector< T >::erase(VectorIterator pos)
{
  size_t idx = static_cast< size_t >(pos - begin());
  erase(idx);
}

template< class T >
template< class IT >
void topit::Vector< T >::insert(VectorIterator pos, IT rangeBegin, IT rangeEnd)
{
  size_t idx = static_cast< size_t >(pos - begin());
  size_t count = static_cast< size_t >(std::distance(rangeBegin, rangeEnd));
  Vector< T > result(getSize() + count);
  for (size_t i = 0; i < idx; ++i) {
    result[i] = (*this)[i];
  }
  size_t j = 0;
  for (IT it = rangeBegin; it != rangeEnd; ++it, ++j) {
    result[idx + j] = *it;
  }
  for (size_t i = idx; i < getSize(); ++i) {
    result[count + i] = (*this)[i];
  }
  swap(result);
}

#endif

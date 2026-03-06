#include <iostream>
#include <cstddef>
#include <stdexcept>

template <class T>
class vector {
public:
    vector()
    {
        this->vector_data = nullptr;
        this->vector_size = 0;
        this->vector_capacity = 0;
    }

    vector(size_t n, const T& value)
    {
        this->vector_size = n;
        this->vector_capacity = n;
        this->vector_data = new T[this->vector_size];
        for (size_t i = 0; i < this->vector_size; i++) {
            this->vector_data[i] = value;
        }
    }

    vector(const vector& vec)
    {
        this->vector_size = vec.vector_size;
        this->vector_capacity = vec.vector_capacity;
        this->vector_data = new T[this->vector_capacity];
        for (size_t i = 0; i < this->vector_size; i++)
        {
            this->vector_data[i] = vec.vector_data[i];
        }
    }

    ~vector()
    {
        delete[] this->vector_data;
    }

    vector& operator= (const vector& vec)
    {
        delete[] this->vector_data;
        this->vector_data = new T[vec.vector_capacity];
        this->vector_capacity = vec.vector_capacity;
        this->vector_size = vec.vector_size;
        for (size_t i = 0; i < vec.vector_size; i++)
        {
            this->vector_data[i] = vec.vector_data[i];
        }
        return *this;
    }

    T& operator[] (size_t index)
    {
        if (index >= vector_size)
        {
            throw std::out_of_range("Index out of range");
        }
        return this->vector_data[index];
    }

    const T& operator[] (size_t index) const
    {
        if (index >= vector_size)
            throw std::out_of_range("Index out of range");
        return vector_data[index];
    }

    T& at(size_t index)
    {
        if (index < this->vector_size)
        {
            return this->vector_data[index];
        }
        else
        {
            throw std::out_of_range("Index out of range");
        }
    }

    const T& at(size_t index) const
    {
        if (index < this->vector_size)
        {
            return this->vector_data[index];
        }
        else
        {
            throw std::out_of_range("Index out of range");
        }
    }

    T& front()
    {
        if (this->vector_size != 0)
        {
            return this->vector_data[0];
        }
        throw std::out_of_range("Index out of range");
    }

    T& back()
    {
        if (this->vector_size != 0)
        {
            return this->vector_data[this->vector_size - 1];
        }
        throw std::out_of_range("Index out of range");
    }

    const T& front() const
    {
        if (this->vector_size != 0)
        {
            return this->vector_data[0];
        }
        throw std::out_of_range("Index out of range");
    }

    const T& back() const
    {
        if (this->vector_size != 0)
        {
            return this->vector_data[this->vector_size - 1];
        }
        throw std::out_of_range("Index out of range");
    }

    T* data()
    {
        return this->vector_data;
    }

    const T* data() const
    {
        return this->vector_data;
    }

    T* begin()
    {
        return this->vector_data;
    }

    T* end()
    {
        return this->vector_data + this->vector_size;
    }

    const T* begin() const
    {
        return this->vector_data;
    }

    const T* end() const
    {
        return this->vector_data + this->vector_size;
    }

    bool empty() const
    {
        return this->vector_size == 0;
    }

    size_t capacity() const
    {
        return this->vector_capacity;
    }

    size_t size() const
    {
        return this->vector_size;
    }

    void reserve(size_t new_capacity)
    {
        if (new_capacity <= this->vector_capacity)
        {
            return ;
        }
        T* new_data = new T[new_capacity];
        for (size_t i = 0; i < this->vector_size; i++)
        {
            new_data[i] = this->vector_data[i];
        }
        delete[] this->vector_data;
        this->vector_data = new_data;
        this->vector_capacity = new_capacity;
    }

    void clear()
    {
        this->vector_size = 0;
    }

    void insert(T* pos, const T& value)
    {
        if (pos > this->vector_data + vector_size || pos < vector_data)
        {
            throw std::out_of_range("Incorrect position");
        }
        T* new_data = new T[this->vector_capacity + 1];
        for (size_t i = 0; i < (pos - vector_data); ++i)
        {
            new_data[i] = vector_data[i];
        }
        size_t index = pos - vector_data;
        new_data[index] = value;
        for (size_t i = index; i < this->vector_size; ++i)
        {
            new_data[i+1] = vector_data[i];
        }
        delete[] this->vector_data;
        this->vector_data = new_data;
        ++this->vector_capacity;
        ++this->vector_size;
    }

    void push_back(const T& value)
    {
        insert(end(), value);
    }

    void pop_back()
    {
        --this->vector_size;
    }

    void swap(vector& other)
    {
        std::swap(this->vector_data, other.vector_data);
        std::swap(this->vector_size, other.vector_size);
        std::swap(this->vector_capacity, other.vector_capacity);
    }

private:
    T* vector_data = nullptr;
    size_t vector_size = 0;
    size_t vector_capacity = 0;
};

int main()
{
    return 0;
}
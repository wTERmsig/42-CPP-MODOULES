template <typename T>
Array<T>::Array(void) : _data(NULL), _size(0)
{
}

// the "()" after new T[n] sets every element to its default value (0 for int)
template <typename T>
Array<T>::Array(unsigned int n) : _data(new T[n]()), _size(n)
{
}

template <typename T>
Array<T>::Array(const Array &other) : _data(new T[other._size]()), _size(other._size)
{
	for (unsigned int i = 0; i < _size; i ++)
		this->_data[i] = other._data[i];
}

template <typename T>
Array<T>	&Array<T>::operator=(const Array &other)
{
	if (this != &other)
	{
		T	*copy = new T[other._size]();

		for (unsigned int i = 0; i < other._size; i ++)
			copy[i] = other._data[i];
		delete [] _data;
		this->_data = copy;
		this->_size = other._size;
	}
	return (*this);
}

template <typename T>
Array<T>::~Array(void)
{
	delete [] _data;
}

// index is unsigned: -2 becomes a huge number, so it is out of bounds too
template <typename T>
T	&Array<T>::operator[](unsigned int index)
{
	if (index >= _size)
		throw OutOfBoundsException();
	return (_data[index]);
}

template <typename T>
const T	&Array<T>::operator[](unsigned int index) const
{
	if (index >= _size)
		throw OutOfBoundsException();
	return (_data[index]);
}

template <typename T>
unsigned int	Array<T>::size() const
{
	return (_size);
}

template <typename T>
const char	*Array<T>::OutOfBoundsException::what() const throw()
{
	return ("index is out of bounds");
}

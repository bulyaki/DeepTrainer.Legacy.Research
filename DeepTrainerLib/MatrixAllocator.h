//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <limits>
#include <iostream>
#include <vector>
#include <memory_resource> // Since C++17

using namespace std;

template <typename T>
class MatrixAllocator
{
public:
	typedef T*		 pointer;
	typedef size_t	 size_type;
	typedef T&       reference;
	typedef const T* const_pointer;
	typedef const T& const_reference;
	typedef T        value_type;
	typedef ptrdiff_t difference_type;

	template <class U>
	struct rebind {
		typedef MatrixAllocator<U> other;
	};

	pointer address(reference value) const
	{
		return &value;
	}
	const_pointer address(const_reference value) const
	{
		return &value;
	}

	MatrixAllocator() throw() {}
	MatrixAllocator(const MatrixAllocator&) throw() {}
	template <class U>
	MatrixAllocator(const MatrixAllocator<U>&) throw() {}
	~MatrixAllocator() throw() {}

	size_type max_size() const throw()
	{
		return numeric_limits<size_t>::max() / sizeof(T);
	}

	pointer allocate(size_type num, const void* = 0)
	{
		return (pointer)(::operator new(num * sizeof(T)));
	}

	void construct(pointer p, const T& value)
	{
		new((void*)p) T(value);
	}

	void destroy(pointer p)
	{
		p->~T();
	}

	void deallocate(pointer p, size_type num) {
		::operator delete((void*)p);
	}
};

template <class T1, class T2>
bool operator== (const MatrixAllocator<T1>&,
	const MatrixAllocator<T2>&) throw() {
	return true;
}
template <class T1, class T2>
bool operator!= (const MatrixAllocator<T1>&,
	const MatrixAllocator<T2>&) throw() {
	return false;
}

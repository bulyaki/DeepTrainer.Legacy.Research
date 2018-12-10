//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#include <limits>
#include <iostream>
#include <vector>
#include <memory_resource> // Since C++17

#ifdef __DEEPTRAINERCUDA__
#include <type_traits>
#include <thrust/host_vector.h>
#include <thrust/system/cpp/memory.h>
template<typename T> using add_pointer = std::add_pointer<T>;
template<typename T> struct add_lvalue_reference { typedef T& type; };
template<typename T>            struct make_const;
template<typename T>            struct make_const< T*                      > { typedef const T* type; };
template<typename T>            struct make_const< const T*                > { typedef const T* type; };

template<typename T, typename U>            __host__ __device__ T naked_cast(U* ptr) { return reinterpret_cast<T>(ptr); }
template<typename T>                       __host__ __device__ T naked_cast(T* ptr) { return ptr; }

template<typename T> struct void_cast;
template<typename T> struct void_cast<const T*> { __host__ __device__ inline void* operator()(const T* ptr) { return reinterpret_cast<void*>(const_cast<T*>(ptr)); } };
template<typename T> struct void_cast { __host__ __device__ inline void* operator()(T ptr) { return reinterpret_cast<void*>(ptr); } };

template<typename T>
struct default_host_delete {
	__host__ __device__ constexpr default_host_delete() noexcept {}
	template<typename U> __host__ __device__ default_host_delete(const default_host_delete<U>& src) noexcept {}
	__host__ __device__ inline void operator()(T* ptr) const 
	{
		if (ptr) cudaFreeHost(void_cast<T*>()(ptr));
	}
};

template<typename T, unsigned Flags = cudaHostAllocDefault>
class MatrixAllocator
{
public:
	typedef T                                            value_type;      //!< element type
	typedef typename std::add_pointer<T>::type                pointer;         //!< pointer to element
	typedef typename std::add_lvalue_reference<T>::type       reference;       //!< reference to element
	typedef typename make_const<pointer>::type           const_pointer;   //!< pointer to constant element
	typedef typename std::add_lvalue_reference<const T>::type const_reference; //!< reference to constant element
	typedef size_t                                       size_type;       //!< quantities of elements
	typedef ptrdiff_t                                    difference_type; //!< difference between two pointers

	template<typename U> struct rebind { typedef MatrixAllocator<U> other; }; //!< its member type U is the equivalent allocator type to allocate elements of type U


public:
	MatrixAllocator() throw() {}

	MatrixAllocator(const MatrixAllocator& alloc) throw() {}

	template<typename U>
	MatrixAllocator(const MatrixAllocator<U>& alloc) throw() {}

	~MatrixAllocator() throw() {}

	inline pointer address(reference x) { return &x; }

	inline const_pointer address(const_reference x) const { return &x; }

	pointer allocate(size_type n, const void* = 0)
	{
		pointer ptr = NULL;
		const cudaError_t result = cudaHostAlloc(reinterpret_cast<void**>(&ptr), n * sizeof(T), Flags);
		if (result != cudaSuccess) throw std::bad_alloc();
		return ptr;
	}

	inline void deallocate(pointer ptr, size_type)
	{
		typedef typename add_pointer<value_type>::type raw_pointer_type;
		default_host_delete<value_type>()(naked_cast<raw_pointer_type>(ptr));
	}

	inline size_type max_size() const throw() { return std::numeric_limits<size_type>::max(); }

	inline void construct(pointer ptr, const_reference val) { new ((void*)ptr) value_type(val); }

	inline void destroy(pointer ptr) { ptr->~value_type(); }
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

#else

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

#endif // __DEEPTRAINERCUDA__

//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

#pragma once

#ifdef __DEEPTRAINERCUDA__
/*
#include <type_traits>
#include <thrust/host_vector.h>
#include <thrust/system/cpp/memory.h>

template<typename T>
struct default_device_delete
{
	__device__ constexpr default_device_delete() noexcept {}
	template<typename U> __device__ default_device_delete(const default_device_delete<U>& src) noexcept {}
	__device__ inline void operator()(T* ptr) const
	{
		if (ptr) cudaFreeDevice(void_cast<T*>()(ptr));
	}
};

template<typename T> pointer T*;

pointer allocate(size_type n, const void* = 0)
{
	pointer ptr = NULL;
	const cudaError_t result = cudaDeviceAlloc(reinterpret_cast<void**>(&ptr), n * sizeof(T), cudaDeviceAllocDefault);
	if (result != cudaSuccess) throw std::bad_alloc();
	return ptr;
}

inline void deallocate(pointer ptr, size_type)
{
	typedef typename add_pointer<value_type>::type raw_pointer_type;
	default_host_delete<value_type>()(naked_cast<raw_pointer_type>(ptr));
}

template <class T, class A, class ...Args>
auto allocator_new(A& alloc, Args&&... args) {
	using TTraits = typeame allocator_traits<A>::template rebind_traits<T>;
	using TAlloc = typename allocator_traits<A>::template rebind_alloc<T>;

	auto a = TAlloc(alloc);
	auto p = TTraits::allocate(a, 1);

	try {
		TTraits::construct(a, to_address(p), std::forward<Args>(args)...);
		return p;
	}
	catch (...) {
		TTraits::deallocate(a, p, 1);
		throw;
	}
}

template <class A, class P>
void allocator_delete(A& alloc, P p) {
	using Elem = typename pointer_traits<P>::element_type;
	using Traits = typename allocator_traits<A>::template rebind_traits<Elem>;

	Traits::destroy(alloc, to_address(p));
	Traits::deallocate(alloc, p, 1);
}

template <class A>
struct allocation_deleter {
	using pointer = typename allocator_traits<A>::pointer;

	A a_;  // exposition only

	allocation_deleter(const A& a) noexcept : a_(a) {}

	void operator()(pointer p) {
		allocator_delete(a_, p);
	}
};

template <class T, class A, class ...Args>
auto allocate_unique(A& alloc, Args&&... args) {
	using TAlloc = typename allocator_traits<A>::rebind_alloc<T>;
	return unique_ptr<T, allocation_deleter<TAlloc>>(allocator_new<T>(alloc, std::forward<Args>(args)...), alloc);
}

template <class T, class A, class ...Args>
auto allocate_shared(A& alloc, Args&&... args) {
	using TAlloc = typename allocator_traits<A>::rebind_alloc<T>;
	return shared_ptr<T, allocation_deleter<TAlloc>>(allocator_new<T>(alloc, std::forward<Args>(args)...), alloc);
}
*/
#else
/*
#include <memory>
#include <xmemory>
template <class T, class A, class ...Args>
auto allocator_new(A& alloc, Args&&... args) {
	using TTraits = typeame allocator_traits<A>::template rebind_traits<T>;
	using TAlloc = typename allocator_traits<A>::template rebind_alloc<T>;

	auto a = TAlloc(alloc);
	auto p = TTraits::allocate(a, 1);

	try {
		TTraits::construct(a, to_address(p), std::forward<Args>(args)...);
		return p;
	}
	catch (...) {
		TTraits::deallocate(a, p, 1);
		throw;
	}
}

template <class A, class P>
void allocator_delete(A& alloc, P p) {
	using Elem = typename pointer_traits<P>::element_type;
	using Traits = typename allocator_traits<A>::template rebind_traits<Elem>;

	Traits::destroy(alloc, to_address(p));
	Traits::deallocate(alloc, p, 1);
}

template <class A>
struct allocation_deleter {
	using pointer = typename allocator_traits<A>::pointer;

	A a_;  // exposition only

	allocation_deleter(const A& a) noexcept : a_(a) {}

	void operator()(pointer p) {
		allocator_delete(a_, p);
	}
};

template <class T, class A, class ...Args>
auto allocate_unique(A& alloc, Args&&... args) {
	using TAlloc = typename allocator_traits<A>::rebind_alloc<T>;
	return unique_ptr<T, allocation_deleter<TAlloc>>(allocator_new<T>(alloc, std::forward<Args>(args)...), alloc);
}

template <class T, class A, class ...Args>
auto allocate_shared(A& alloc, Args&&... args) {
	using TAlloc = typename allocator_traits<A>::rebind_alloc<T>;
	return shared_ptr<T, allocation_deleter<TAlloc>>(allocator_new<T>(alloc, std::forward<Args>(args)...), alloc);
}
*/
#endif

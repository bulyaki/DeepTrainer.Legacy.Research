//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

#pragma once

#ifdef __DEEPTRAINERCUDA__

#include <type_traits>
#include <thrust/device_vector.h>
#include <thrust/system/cpp/memory.h>

namespace DeepTrainer
{
	namespace StaticGraph
	{
		template<typename T> using add_pointer = std::add_pointer<T>;
		template<typename T> struct add_lvalue_reference { typedef T& type; };
		template<typename T> struct make_const;
		template<typename T> struct make_const<T*> { typedef const T* type; };
		template<typename T> struct make_const<const T*> { typedef const T* type; };

		template<typename T, typename U> __host__ __device__ T naked_cast(U* ptr) { return reinterpret_cast<T>(ptr); }
		template<typename T> __host__ __device__ T naked_cast(T* ptr) { return ptr; }

		template<typename T> struct void_cast;
		template<typename T> struct void_cast<const T*> { __host__ __device__ inline void* operator()(const T* ptr) { return reinterpret_cast<void*>(const_cast<T*>(ptr)); } };
		template<typename T> struct void_cast { __host__ __device__ inline void* operator()(T ptr) { return reinterpret_cast<void*>(ptr); } };

		template<typename T>
		struct default_host_delete
		{
			__host__ __device__ constexpr default_host_delete() noexcept {}
			template<typename U> __host__ __device__ default_host_delete(const default_host_delete<U>& src) noexcept {}
			__host__ __device__ inline void operator()(T* ptr) const
			{
				if (ptr) cudaFreeHost(void_cast<T*>()(ptr));
			}
		};

		template<typename T>
		struct default_device_delete {
			__host__ __device__ default_device_delete() noexcept {}
			template<typename U> __host__ __device__ default_device_delete(const default_device_delete<U>& src) noexcept {}
			__host__ __device__ inline void operator()(T* ptr) const {
				if (ptr) cudaFree(void_cast<T*>()(ptr));
			}
		};

		template<typename T, unsigned Flags = cudaHostAllocDefault>
		class HostMatrixAllocator
		{
		public:
			typedef T                                            value_type;      //!< element type
			typedef typename std::add_pointer<T>::type                pointer;         //!< pointer to element
			typedef typename std::add_lvalue_reference<T>::type       reference;       //!< reference to element
			typedef typename make_const<pointer>::type           const_pointer;   //!< pointer to constant element
			typedef typename std::add_lvalue_reference<const T>::type const_reference; //!< reference to constant element
			typedef size_t                                       size_type;       //!< quantities of elements
			typedef ptrdiff_t                                    difference_type; //!< difference between two pointers

			template<typename U> struct rebind { typedef HostMatrixAllocator<U> other; }; //!< its member type U is the equivalent allocator type to allocate elements of type U


		public:
			HostMatrixAllocator() throw() {}

			HostMatrixAllocator(const HostMatrixAllocator& alloc) throw() {}

			template<typename U>
			HostMatrixAllocator(const HostMatrixAllocator<U>& alloc) throw() {}

			~HostMatrixAllocator() throw() {}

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
		bool operator== (const HostMatrixAllocator<T1>&,
			const HostMatrixAllocator<T2>&) throw() {
			return true;
		}
		template <class T1, class T2>
		bool operator!= (const HostMatrixAllocator<T1>&,
			const HostMatrixAllocator<T2>&) throw() {
			return false;
		}



		template<typename T>
		class DeviceMatrixAllocator
		{

		public:
			typedef T                                                   value_type;      //!< element type
			typedef typename DeepTrainer::add_pointer<T>::type                pointer;         //!< pointer to element
			typedef typename DeepTrainer::add_lvalue_reference<T>::type       reference;       //!< reference to element
			typedef typename make_const<pointer>::type                  const_pointer;   //!< pointer to constant element
			typedef typename DeepTrainer::add_lvalue_reference<const T>::type const_reference; //!< reference to constant element
			typedef std::size_t                                         size_type;       //!< quantities of elements
			typedef std::ptrdiff_t                                      difference_type; //!< difference between two pointers
			template<typename U> struct rebind { typedef DeviceMatrixAllocator<U> other; }; //!< its member type U is the equivalent allocator type to allocate elements of type U

		public:
			__host__ __device__ DeviceMatrixAllocator() throw() {}
			__host__ __device__ DeviceMatrixAllocator(const DeviceMatrixAllocator& alloc) throw() {}
			template<typename U>
			__host__ __device__ DeviceMatrixAllocator(const DeviceMatrixAllocator<U>& alloc) throw() {}
			__host__ __device__ ~DeviceMatrixAllocator() throw() {}
			__host__ __device__ inline pointer address(reference x) { return &x; }
			__host__ __device__ inline const_pointer address(const_reference x) const { return &x; }
			__host__ pointer allocate(size_type n, std::allocator<void>::const_pointer hint = 0)
			{
				pointer ptr = NULL;
				const cudaError_t result = cudaMalloc(reinterpret_cast<void**>(&ptr), n * sizeof(T));
				if (result != cudaSuccess) throw std::bad_alloc();
				return ptr;
			}
			__host__ inline void deallocate(pointer ptr, size_type)
			{
				typedef typename add_pointer<value_type>::type raw_pointer_type;
				default_device_delete<value_type>()(naked_cast<raw_pointer_type>(ptr));
			}
			__host__ __device__ inline size_type max_size() const throw() { return std::numeric_limits<size_type>::max(); }
			__device__ inline void construct(pointer ptr, const_reference val); // not supported on device
			__device__ inline void destroy(pointer ptr); // not supported on device

		};

		template <class T1, class T2>
		bool operator== (const DeviceMatrixAllocator<T1>&,
			const DeviceMatrixAllocator<T2>&) throw() {
			return true;
		}
		template <class T1, class T2>
		bool operator!= (const DeviceMatrixAllocator<T1>&,
			const DeviceMatrixAllocator<T2>&) throw() {
			return false;
		}


		template <typename T>
		using Vector = device_vector<T, DeviceMatrixAllocator<T>>;
		using Vector = device_vector<MatrixType, DeviceMatrixAllocator<MatrixType>>;
	}
}

#else

#include <limits>
#include <iostream>
#include <vector>
#include <memory_resource> // Since C++17

namespace DeepTrainer
{
	namespace StaticGraph
	{

		using namespace std;

		template <typename T>
		class DefaultMatrixAllocator //: public std::allocator<T> {};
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
				typedef DefaultMatrixAllocator<U> other;
			};

			pointer address(reference value) const
			{
				return &value;
			}
			const_pointer address(const_reference value) const
			{
				return &value;
			}

			DefaultMatrixAllocator() throw() {}
			DefaultMatrixAllocator(const DefaultMatrixAllocator&) throw() {}
			template <class U>
			DefaultMatrixAllocator(const DefaultMatrixAllocator<U>&) throw() {}
			~DefaultMatrixAllocator() throw() {}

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
		bool operator== (const DefaultMatrixAllocator<T1>&,
			const DefaultMatrixAllocator<T2>&) throw() {
			return true;
		}
		template <class T1, class T2>
		bool operator!= (const DefaultMatrixAllocator<T1>&,
			const DefaultMatrixAllocator<T2>&) throw() {
			return false;
		}

		template <typename T>
		using Vector = std::vector<T, DefaultMatrixAllocator<T>>;
	}
}

#endif // __DEEPTRAINERCUDA__

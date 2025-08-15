#pragma once
#include<iostream>
#include<memory>
#include<mutex>
template <typename T>
class Base{
public:
virtual ~Base()=default;
virtual T* construct()=0;
};

template<typename T,typename... Args> 
class Tuple:public Base<T>{
public:
Tuple(Args&&... args):tuple(std::forward<Args>(args)...){}
Tuple(Tuple&&  other){
  tuple=move(other.tuple);
}
 T* construct()override{return std::apply([](auto&&... args) {
        return new T(std::forward<decltype(args)>(args)...);
            },tuple);
            }
 private:
 std::tuple<Args...>tuple;
};

template<typename T>
class Lazy_ptr {
public:
    Lazy_ptr() = default;
    template<typename... Args>
    explicit Lazy_ptr(Args&&... args);
    Lazy_ptr(Lazy_ptr&& other) noexcept;
    Lazy_ptr& operator=(Lazy_ptr&& other) noexcept;
    Lazy_ptr(const Lazy_ptr&) = delete;
    Lazy_ptr& operator=(const Lazy_ptr&) = delete;
    ~Lazy_ptr();
    T& operator*();
    const T& operator*() const;
    T* operator->();
    const T* operator->() const;
    T* get();
    const T* get()const;
    bool is_construct() const noexcept;
    void reset();
    template<typename... Args>
    void reset(Args&&... args);
    explicit operator bool() const noexcept;
    private:
    mutable std::recursive_mutex mut;
    mutable bool is_constructed;
    mutable T* obj;
    Base<T>* tup;
};

template<typename T>
template<typename... Args>
Lazy_ptr<T>::Lazy_ptr(Args&&... args):is_constructed(false),obj(nullptr),
tup{new Tuple<T,Args...>(std::forward<Args>(args)...)}{}

template<typename T>
const T* Lazy_ptr<T>::operator->()const{
   std::lock_guard<std::recursive_mutex>lock(mut);
    if(is_constructed){
        return obj;
    }
    is_constructed=true;
     obj=tup->construct();
     return obj;
     }  

   template<typename T>
T*Lazy_ptr<T>::operator->(){
  std::lock_guard<std::recursive_mutex>lock(mut);
       return const_cast<T*>(static_cast<const Lazy_ptr<T>*>(this)->operator->());
   } 

template<typename T>
const T& Lazy_ptr<T>::operator*()const {
    std::lock_guard<std::recursive_mutex>lock(mut);
       if(is_constructed){
        return *obj;
    }
    is_constructed = true;
    obj = tup->construct();
    return *obj;
   }

   template<typename T>
    T& Lazy_ptr<T>::operator*() {
    std::lock_guard<std::recursive_mutex>lock(mut);
    return const_cast<T&>(static_cast<const Lazy_ptr<T>&>(*this).operator*());
    }  

    template<typename T> 
    const T* Lazy_ptr<T>::get()const{
     std::lock_guard<std::recursive_mutex>lock(mut);
              if(is_constructed) {
                return obj;
              }
              is_constructed = true;
              obj = tup->construct();
              return obj;
    }

    template<typename T>
     T* Lazy_ptr<T>::get() {
        std::lock_guard<std::recursive_mutex>lock(mut);
        return const_cast<T*>(static_cast<const Lazy_ptr<T>*>(this)->get());
    }

    template <typename T>
    bool Lazy_ptr<T>::is_construct() const noexcept {
        return is_constructed;
    }

template <typename T>
void Lazy_ptr<T>::reset() {
  std::lock_guard<std::recursive_mutex>lock(mut);
    if(is_constructed == false){
        return;
    }
    delete obj;
    obj = nullptr;
    is_constructed = false;
   } 

template<typename T>
template<typename... Args>
void Lazy_ptr<T>::reset(Args&&... args) {
std::lock_guard<std::recursive_mutex>lock(mut);
delete obj;
obj = nullptr;
delete tup;
tup = new Tuple<T,Args...>(std::forward<Args>(args)...);
is_constructed = false;
  }

template<typename T>
 Lazy_ptr<T>::operator bool() const noexcept {
   return is_constructed;
  } 
template<typename T>
Lazy_ptr<T>::Lazy_ptr(Lazy_ptr&& other) noexcept {
    std::lock_guard<std::recursive_mutex>lock(mut);
    obj = other.obj;
    tup = other.tup;
    is_constructed = other.is_constructed;
    other.obj = nullptr;
    other.tup = nullptr;
    other.is_constructed = false;
  }
template<typename T>
Lazy_ptr<T>& Lazy_ptr<T>::operator=(Lazy_ptr&& other) noexcept {
   std::lock_guard<std::recursive_mutex>lock(mut);
     if(this == &other){
        return *this;
     }
     delete obj;
     delete tup;
     obj = other.obj;
     tup = other.tup;
     is_constructed = other.is_constructed;
     return *this;
 }
 template<typename T>
 Lazy_ptr<T>::~Lazy_ptr(){
    delete obj;
    delete tup;
    is_constructed=false;
 }
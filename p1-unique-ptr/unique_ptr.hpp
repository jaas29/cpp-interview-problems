#pragma once

template <typename T>

class UniquePtr
{
public:
    explicit UniquePtr(T *raw = nullptr) : ptr_(raw) {}
    ~UniquePtr() { delete ptr_; }
    UniquePtr(const UniquePtr &) = delete;
    UniquePtr &operator=(const UniquePtr &) = delete;
    T *get() const { return ptr_; }

    UniquePtr(UniquePtr &&other) noexcept : ptr_(other.ptr_)
    {
        other.ptr_ = nullptr;
    }
    UniquePtr &operator=(UniquePtr &&other) noexcept
    {
        if (this != &other)
        {
            delete ptr_;
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }
    void reset(T *p = nullptr)
    {
        T *old = ptr_;
        ptr_ = p;
        delete old;
    }
    T &operator*() const { return *ptr_; }
    T *operator->() const { return ptr_; }

private:
    T *ptr_;
};

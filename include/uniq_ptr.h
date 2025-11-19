#ifndef UNIQ_PTR_H
#define UNIQ_PTR_H
#include <memory>
#include <utility>


// T[] type traits
//std::conditional_t<>
template<typename T>
struct is_arr : std::false_type {
};

template<typename T, std::size_t N>
struct is_arr<T[N]> : std::true_type {
};

template<class Type, class TDeleter = std::default_delete<Type> >
class UniquePointer {
    using pointer = Type *;
    using element_type = Type;
    using deleter_type = TDeleter;

    struct ControlBlock {
        pointer m_ptr;
        std::conditional_t<std::is_empty_v<TDeleter>, std::nullptr_t, TDeleter> m_deleter;

        ControlBlock() : m_ptr(nullptr), m_deleter() {}
        explicit ControlBlock(pointer ptr) : m_ptr(ptr), m_deleter() {}
        ControlBlock(pointer ptr, TDeleter&& deleter) : m_ptr(ptr) {
            if constexpr (!std::is_empty_v<TDeleter>) {
                m_deleter = deleter;
            }
        }
    } control_block;

public:
    // Disable copy from lvalue.
    UniquePointer(const UniquePointer &) = delete;
    UniquePointer &operator=(const UniquePointer &) = delete;

public: // Constructors and destructor.
    UniquePointer() : control_block() {
    };

    explicit UniquePointer(pointer pObject) : control_block(pObject) {
    };

    UniquePointer(UniquePointer &&other) noexcept : control_block(other.release(),
                                                                  std::move(other.get_deleter())) {
    }; // Move constructor.

    ~UniquePointer() noexcept {
        if (control_block.m_ptr) {
            get_deleter()(control_block.m_ptr);
        }
    };

    // Assignment. move
    UniquePointer &operator=(UniquePointer &&other) noexcept {
        if (this != &other) {
            reset(other.release());
            get_deleter() = std::move(other.get_deleter());
        }
        return *this;
    };

    UniquePointer &operator=(pointer pObject) noexcept {
        reset(pObject);
        return *this;
    };

    // Observers.
    Type &operator*() const noexcept {
        return *get();
    }; // Dereference the stored pointer.

    Type *operator->() const noexcept {
        return get();
    }; // Return the stored pointer.

    explicit operator bool() const noexcept {
        return control_block.m_ptr != nullptr;
    }; // Return false if the stored pointer is null.

    pointer get() const noexcept {
        return control_block.m_ptr;
    }; // Return the stored pointer.

    TDeleter &get_deleter() noexcept {
        if constexpr (std::is_empty_v<TDeleter>) {
            static TDeleter dell;
            return dell;
        }else{
            return control_block.m_deleter;
        }; // Return a reference to the stored deleter.
    }
    // Modifiers.
    pointer release() noexcept {
        pointer old_ptr(control_block.m_ptr);
        control_block.m_ptr = nullptr;
        return old_ptr;
    }; // Release ownership of any stored pointer.

    void reset(pointer pObject = nullptr) noexcept {
        pointer old_ptr(control_block.m_ptr);
        control_block.m_ptr = pObject;
        if (old_ptr) {
            get_deleter()(old_ptr);
        }
    }; // Replace the stored pointer.

    void swap(UniquePointer &other) noexcept {
        std::swap(control_block.m_ptr, other.control_block.m_ptr);
        if constexpr (!std::is_empty_v<TDeleter>) {
            std::swap(control_block.m_deleter, other.control_block.m_deleter);
        }
    }; // Exchange the pointer with another object.
};

template<typename T, typename... Args>
UniquePointer<T> make_unique(Args &&... args) {
    return UniquePointer<T>(new T(std::forward<Args>(args)...));
} //make_unique

#endif //UNIQ_PTR_H
